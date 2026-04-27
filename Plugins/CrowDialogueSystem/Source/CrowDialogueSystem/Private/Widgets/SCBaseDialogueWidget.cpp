//  Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Widgets/SCBaseDialogueWidget.h"

#include "GameplayTagAssetInterface.h"
#include "Components/DynamicEntryBox.h"
#include "Components/PanelWidget.h"
#include "Components/RichTextBlock.h"
#include "Structs/SCDialogueLine.h"
#include "Widgets/SCBaseDialogueOptionWidget.h"

void USCBaseDialogueWidget::InitializeDialogue(USCBaseDialogueComponent* InDialogueComponentRef)
{
	DialogueComponentRef = InDialogueComponentRef;
}

void USCBaseDialogueWidget::UpdateDialogueWidget(const int32 DialogueIndex, const FSCDialogueLine& DialogueLine)
{
	if (!EntryBox_Options)
	{
		UE_LOG(LogSlate, Error, TEXT("Dialogue Widget, EntryBox Options NOT Valid!"));
		return;
	}
	
	if (DialogueLine.Options.IsEmpty())
	{
		UE_LOG(LogSlate, Error, TEXT("Dialogue Widget, Options are EMPTY!"));
		return;
	}
	
	if (RichText_SpeakerName)
	{
		FText FinalSpeakerName = !DialogueLine.SpeakerName.IsEmpty() ? DialogueLine.SpeakerName : (DialogueComponentRef.IsValid() ? DialogueComponentRef->SpeakerName : FText::GetEmpty());
		RichText_SpeakerName->SetText(FinalSpeakerName);
	}
	
	if (RichText_Dialogue)
	{
		RichText_Dialogue->SetText(DialogueLine.DialogueText);
	}
	
	EntryBox_Options->Reset(true);
	
	if (DialogueComponentRef.IsValid())
	{
		for (int32 i = 0; i < DialogueLine.Options.Num(); i++)
		{
			if (!DialogueLine.Options[i].RequiredTags.IsEmpty())
			{
				IGameplayTagAssetInterface* TagInterface = Cast<IGameplayTagAssetInterface>(DialogueComponentRef.Get());
			
				if (!TagInterface || !TagInterface->HasAllMatchingGameplayTags(DialogueLine.Options[i].RequiredTags))
				{
					continue;
				}
			}
		
			USCBaseDialogueOptionWidget* NewOptionWidget = EntryBox_Options->CreateEntry<USCBaseDialogueOptionWidget>();
			if (NewOptionWidget)
			{
				NewOptionWidget->InitializeDialogueOption(DialogueComponentRef.Get(), DialogueLine.Options[i].OptionText, i, DialogueIndex);
			}  
		}
		
	}
}