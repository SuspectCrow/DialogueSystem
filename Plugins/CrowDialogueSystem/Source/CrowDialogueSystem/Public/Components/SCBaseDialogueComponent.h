//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"


#include "SCBaseDialogueComponent.generated.h"

class USCBaseDialogueWidget;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnConversationClosed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDialogueStarted, int32, DialogueTreeIndex, int32, DialogueIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDialogueOptionSelected, int32, DialogueTreeIndex, int32, DialogueIndex, int32, SelectedOptionIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOptionNotify, FName, NotifyKey);
DECLARE_DYNAMIC_DELEGATE(FOnBindOptionNotify);


UENUM()
enum class ESCDialogueState : uint8
{
	PassThrough,
	Updated
};

USTRUCT(BlueprintType)
struct FSCDialogueLine
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText SpeakerName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText DialogueText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FText> Options;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<USoundBase> Audio;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UAnimMontage> Animation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bUseGenericMontage = true;
};

UCLASS(ClassGroup=(Custom), BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
class CROWDIALOGUESYSTEM_API USCBaseDialogueComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USCBaseDialogueComponent();
	
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintAssignable)
	FOnConversationClosed OnConversationClosed;
	
	UPROPERTY(BlueprintAssignable)
	FOnDialogueStarted OnDialogueStarted;
	
	UPROPERTY(BlueprintAssignable)
	FOnDialogueOptionSelected OnDialogueOptionSelected;
	
	UPROPERTY(BlueprintAssignable)
	FOnOptionNotify OnOptionNotify;
	
	/**
	 * @param RequestKey 
	 * @param OnMatchEvent 
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Dialogue")
	void BindSingleOptionNotify(const FName RequestKey, FOnBindOptionNotify OnMatchEvent);
	
	UFUNCTION(BlueprintCallable)
	void OpenConversation();
	
	UFUNCTION(BlueprintCallable)
	void CloseConversation();
	
	UFUNCTION(BlueprintImplementableEvent)
	void Dialogue();
	
	/**
	 * @param DialogueLine 
	 * @param DialogueState 
	 * @param OptionIndex 
	 */
	UFUNCTION(BlueprintCallable, meta=(ExpandEnumAsExecs="DialogueState"))
	void AddDialogue(
		const FSCDialogueLine& DialogueLine,
		ESCDialogueState& DialogueState,
		int32& OptionIndex);
	
	UFUNCTION()
	void UpdateSelectedOption(int32 InDialogueIndex, int32 InOptionIndex);
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<USCBaseDialogueWidget> DialogueWidgetClass;
	
	UPROPERTY(EditAnywhere)
	int32 DialogueWidgetViewportIndex = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText SpeakerName;
	
	UPROPERTY(EditAnywhere)
	bool bUseAudio;
	
	UPROPERTY(EditAnywhere)
	bool bUseAnimation;
	
	UPROPERTY(EditAnywhere)
	FName MontageToPlayMeshTag;
	
	UPROPERTY(EditAnywhere)
	TSet<TSoftObjectPtr<UAnimMontage>> GenericDialogueMontages;

protected:

	UFUNCTION(BlueprintCallable)
	void ProgressDialogue();
	
	UFUNCTION(BlueprintCallable)
	void ClearDialogueProgress();
	
	UFUNCTION(BlueprintCallable)
	void RemoveDialogueProgress(int32 ProgressSteps);
	
	UFUNCTION(BlueprintCallable)
	void SetDialogueProgress(int32 InDialogueTreeIndex);
	
	/**
	 * @param Key 
	 */
	UFUNCTION(BlueprintCallable, meta=(CompactNodeTitle="Notify Option"))
	void NotifyOption(const FName Key);
	
	UFUNCTION(BlueprintCallable, meta=(CompactNodeTitle="Reset All Notifies"))
	void ResetAllTriggeredNotifies();
	
	UFUNCTION(BlueprintCallable, meta=(CompactNodeTitle="Reset Notify"))
	void ResetTriggeredNotify(FName Key);
	
	UPROPERTY(BlueprintReadOnly)
	int32 DialogueIndex;
	
	UPROPERTY(BlueprintReadOnly)
	int32 DialogueTreeIndex;
	
private:
	void PlayDialogueAudio(TSoftObjectPtr<USoundBase> InAudio);
	
	void PlayDialogueAnimation(TSoftObjectPtr<UAnimMontage> InAnimMontage, const bool bUseGenericMontage);
	
	void AssignGenericMontage();
	
	void PlayLoadedMontage(UAnimMontage* InAnimMontage);
	
	UPROPERTY()
	USCBaseDialogueWidget* DialogueWidget;
	
	UPROPERTY()
	TMap<int32, int32> DialogueProgress;
	
	UPROPERTY()
	TArray<USkeletalMeshComponent*> SkeletalMeshes;
	
	UPROPERTY()
	TSoftObjectPtr<UAnimMontage> ActiveMontage;
	
	UPROPERTY()
	UAudioComponent* AudioComponent;
	
	UPROPERTY()
	TSet<FName> TriggeredNotifies;
	
	UPROPERTY()
	TMap<FName, FOnBindOptionNotify> OptionNotifyDelegates;
	
public:
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE TMap<int32, int32> GetDialogueProgress() const { return DialogueProgress; }
};