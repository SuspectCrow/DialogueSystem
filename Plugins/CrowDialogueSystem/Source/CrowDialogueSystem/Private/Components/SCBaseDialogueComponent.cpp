//  Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Components/SCBaseDialogueComponent.h"

#include "Blueprint/UserWidget.h"
#include "Components/AudioComponent.h"
#include "Engine/CompositeDataTable.h"
#include "Structs/SCDialogueLine.h"
#include "Structs/SCDialogueTableRow.h"
#include "Widgets/SCBaseDialogueWidget.h"


USCBaseDialogueComponent::USCBaseDialogueComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USCBaseDialogueComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (bUseAudio)
	{
		AudioComponent = Cast<UAudioComponent>(GetOwner()->AddComponentByClass(UAudioComponent::StaticClass(), false, FTransform(), false));
		if (AudioComponent)
		{
			AudioComponent->RegisterComponent();
		}
	}
	
	if (bUseAnimation)
	{
		SkeletalMeshes.Empty();
		TArray<UActorComponent*> FoundComponents = GetOwner()->GetComponentsByTag(USkeletalMeshComponent::StaticClass(), MontageToPlayMeshTag);
		
		for (UActorComponent* Comp : FoundComponents)
		{
			if (USkeletalMeshComponent* SkelMeshComp = Cast<USkeletalMeshComponent>(Comp))
			{
				SkeletalMeshes.Add(SkelMeshComp);
			}
		}
	}
}

void USCBaseDialogueComponent::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	TagContainer = OwnedGameplayTags;
}

void USCBaseDialogueComponent::AddDialogue(
	const FSCDialogueLine& DialogueLine,
	ESCDialogueState& DialogueState,
	int32& OptionIndex)
{
	DialogueState = ESCDialogueState::PassThrough;
	OptionIndex = 0;
	
	DialogueIndex++;
	if (DialogueProgress.Contains(DialogueIndex))
	{
		int32 InOptionIndex = *DialogueProgress.Find(DialogueIndex);
		OptionIndex = InOptionIndex;
		DialogueState = ESCDialogueState::PassThrough;
		return;
	}
	else
	{
		if (DialogueWidget)
		{
			DialogueWidget->UpdateDialogueWidget(DialogueIndex, DialogueLine);
			OptionIndex = 0;
			DialogueState = ESCDialogueState::Updated;
			
			PlayDialogueAudio(DialogueLine.Audio);
			PlayDialogueAnimation(DialogueLine.Animation, DialogueLine.bUseGenericMontage);
			
			OnDialogueStarted.Broadcast(DialogueTreeIndex, DialogueIndex);
			return;
		}
	}
}

void USCBaseDialogueComponent::AddDialogueFromComposite(FName RowName, ESCDialogueState& DialogueState, int32& OptionIndex)
{
	if (!DialogueCompositeTable)
	{
		UE_LOG(LogTemp, Error, TEXT("DialogueCompositeTable is NULL on %s"), *GetOwner()->GetName());
		DialogueState = ESCDialogueState::PassThrough;
		return;
	}

	FSCDialogueLine FoundLine;
	if (GetDialogueRowData(DialogueCompositeTable, RowName, FoundLine))
	{
		AddDialogue(FoundLine, DialogueState, OptionIndex);
	}
	else
	{
		DialogueState = ESCDialogueState::PassThrough;
	}
}

void USCBaseDialogueComponent::AddDialogueFromTable(UDataTable* TargetTable, FName RowName, ESCDialogueState& DialogueState, int32& OptionIndex)
{
	if (!TargetTable)
	{
		UE_LOG(LogTemp, Error, TEXT("TargetTable is NULL in AddDialogueFromTable call."));
		DialogueState = ESCDialogueState::PassThrough;
		return;
	}

	FSCDialogueLine FoundLine;
	if (GetDialogueRowData(TargetTable, RowName, FoundLine))
	{
		AddDialogue(FoundLine, DialogueState, OptionIndex);
	}
	else
	{
		DialogueState = ESCDialogueState::PassThrough;
	}
}

bool USCBaseDialogueComponent::GetDialogueRowData(const UDataTable* Table, FName RowName, FSCDialogueLine& OutLine)
{
	if (!Table || RowName.IsNone()) return false;
	
	const FSCDialogueTableRow* FoundRow = Table->FindRow<FSCDialogueTableRow>(RowName, TEXT("DialogueContext"));
	
	if (FoundRow)
	{
		OutLine = FoundRow->DialogueData;
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Row %s not found in table %s"), *RowName.ToString(), *Table->GetName());
	return false;
}

void USCBaseDialogueComponent::UpdateSelectedOption(int32 InDialogueIndex, int32 InOptionIndex)
{
	OnDialogueOptionSelected.Broadcast(DialogueTreeIndex, InDialogueIndex, InOptionIndex);
	DialogueProgress.Add(InDialogueIndex, InOptionIndex);
	ProgressDialogue();
}

void USCBaseDialogueComponent::BindSingleOptionNotify(const FName RequestKey, FOnBindOptionNotify OnMatchEvent)
{
	if (RequestKey.IsNone()) return;
	OptionNotifyDelegates.Add(RequestKey, OnMatchEvent);
}

void USCBaseDialogueComponent::OpenConversation()
{
	if (DialogueWidget)
	{
		DialogueWidget->RemoveFromParent();
		DialogueWidget = nullptr;
	}
    
	DialogueWidget = CreateWidget<USCBaseDialogueWidget>(GetWorld(), DialogueWidgetClass);
	if (!ensureMsgf(DialogueWidget, TEXT("DialogueWidget could not be created. Is DialogueWidgetClass set?")))
	{
		return;
	}
    
	DialogueWidget->InitializeDialogue(this);
	DialogueWidget->AddToViewport(DialogueWidgetViewportIndex);
	ProgressDialogue();
}

void USCBaseDialogueComponent::CloseConversation()
{
	if (DialogueWidget)
	{
		DialogueWidget->RemoveFromParent();
	}
	OnConversationClosed.Broadcast();
}

void USCBaseDialogueComponent::ProgressDialogue()
{
	DialogueIndex = -1;
	Dialogue();
}

void USCBaseDialogueComponent::ClearDialogueProgress()
{
	DialogueProgress.Empty();
}

void USCBaseDialogueComponent::RemoveDialogueProgress(int32 ProgressSteps)
{
	for (int i = ProgressSteps; i >= 0; --i)
	{
		DialogueProgress.Remove(DialogueIndex - i);
	}
}

void USCBaseDialogueComponent::SetDialogueProgress(int32 InDialogueTreeIndex)
{
	DialogueTreeIndex = InDialogueTreeIndex;
	ClearDialogueProgress();
}

void USCBaseDialogueComponent::NotifyOption(const FName Key)
{
	if (Key.IsNone() || TriggeredNotifies.Contains(Key))
	{
		return;
	}

	TriggeredNotifies.Add(Key);
	OnOptionNotify.Broadcast(Key);
	
	if (OptionNotifyDelegates.Find(Key))
	{
		OptionNotifyDelegates.Find(Key)->ExecuteIfBound();
	}
}

void USCBaseDialogueComponent::ResetAllTriggeredNotifies()
{
	TriggeredNotifies.Empty();
}

void USCBaseDialogueComponent::ResetTriggeredNotify(FName Key)
{
	if (TriggeredNotifies.IsEmpty() || !Key.IsValid()) return;
	if (TriggeredNotifies.Contains(Key))
	{
		TriggeredNotifies.Remove(Key);
	}
}

void USCBaseDialogueComponent::PlayDialogueAudio(TSoftObjectPtr<USoundBase> InAudio)
{
	if (InAudio.IsNull() || !AudioComponent) return;
	
	if (USoundBase* Sound = InAudio.Get())
	{
		AudioComponent->SetSound(Sound);
		AudioComponent->Play();
	}
	else
	{
		InAudio.LoadAsync(FLoadSoftObjectPathAsyncDelegate::CreateWeakLambda(this, [this, InAudio](const FSoftObjectPath& LoadedPath, UObject* LoadedObject)
		{
			if (USoundBase* LoadedSound = InAudio.Get())
			{
				AudioComponent->SetSound(LoadedSound);
				AudioComponent->Play();
			}
		}));
	}
}

void USCBaseDialogueComponent::PlayDialogueAnimation(TSoftObjectPtr<UAnimMontage> InAnimMontage, const bool bUseGenericMontage)
{
	if (!bUseAnimation || SkeletalMeshes.IsEmpty()) return;
	
	ActiveMontage = InAnimMontage;
	
	if (ActiveMontage.IsNull() && bUseGenericMontage)
	{
		AssignGenericMontage();
	}

	if (!ActiveMontage.IsNull())
	{
		ActiveMontage.LoadAsync(FLoadSoftObjectPathAsyncDelegate::CreateWeakLambda(this, [this](const FSoftObjectPath& LoadedPath, UObject* LoadedObject)
		{
			if (UAnimMontage* LoadedMontage = Cast<UAnimMontage>(LoadedObject))
			{
				PlayLoadedMontage(LoadedMontage);
			}
		}));
	}
}

void USCBaseDialogueComponent::AssignGenericMontage()
{
	if (GenericDialogueMontages.IsEmpty()) return;
	ActiveMontage = GenericDialogueMontages.Array()[FMath::RandRange(0, GenericDialogueMontages.Num() - 1)];
}

void USCBaseDialogueComponent::PlayLoadedMontage(UAnimMontage* InAnimMontage)
{
	if (!InAnimMontage || SkeletalMeshes.IsEmpty()) return;
	
	for (USkeletalMeshComponent* SkeletalMesh : SkeletalMeshes)
	{
		SkeletalMesh->GetAnimInstance()->Montage_Play(InAnimMontage);
	} 
		
}