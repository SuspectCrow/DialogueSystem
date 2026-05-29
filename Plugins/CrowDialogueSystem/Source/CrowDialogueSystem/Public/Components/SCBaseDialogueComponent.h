//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagAssetInterface.h"
#include "Components/ActorComponent.h"


#include "SCBaseDialogueComponent.generated.h"

class UCompositeDataTable;
struct FSCDialogueTableRow;
class USCBaseDialogueWidget;
struct FSCDialogueLine;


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

UCLASS(ClassGroup=(Custom), BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
class CROWDIALOGUESYSTEM_API USCBaseDialogueComponent : public UActorComponent, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	USCBaseDialogueComponent();
	
	virtual void BeginPlay() override;
	
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
	
	UPROPERTY(BlueprintAssignable, Category = "SC|Dialogue")
	FOnConversationClosed OnConversationClosed;
	
	UPROPERTY(BlueprintAssignable, Category = "SC|Dialogue")
	FOnDialogueStarted OnDialogueStarted;
	
	UPROPERTY(BlueprintAssignable, Category = "SC|Dialogue")
	FOnDialogueOptionSelected OnDialogueOptionSelected;
	
	UPROPERTY(BlueprintAssignable, Category = "SC|Dialogue")
	FOnOptionNotify OnOptionNotify;
	
	/**
	 * @param RequestKey 
	 * @param OnMatchEvent 
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Dialogue")
	void BindSingleOptionNotify(const FName RequestKey, FOnBindOptionNotify OnMatchEvent);
	
	UFUNCTION(BlueprintCallable, Category = "SC|Dialogue")
	void OpenConversation();
	
	UFUNCTION(BlueprintCallable, Category = "SC|Dialogue")
	void CloseConversation();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "SC|Dialogue")
	void Dialogue();
	
	/**
	 * @param DialogueLine 
	 * @param DialogueState 
	 * @param OptionIndex 
	 */
	UFUNCTION(BlueprintCallable, meta=(BlueprintInternalUseOnly = "true",ExpandEnumAsExecs="DialogueState"), Category = "SC|Dialogue")
	void AddDialogue(
		const FSCDialogueLine& DialogueLine,
		ESCDialogueState& DialogueState,
		int32& OptionIndex);
	
	/**
	 * Adds a dialogue line by searching a RowName within the public DialogueCompositeTable.
	 * @param RowName The unique identifier of the dialogue row.
	 * @param DialogueState Returns the update state for Blueprint flow control.
	 * @param OptionIndex Returns the current option index if already progressed.
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Dialogue", meta = (BlueprintInternalUseOnly = "true", ExpandEnumAsExecs = "DialogueState"))
	void AddDialogueFromComposite(
		FName RowName,
		ESCDialogueState& DialogueState,
		int32& OptionIndex);

	/**
	 * Adds a dialogue line by searching a RowName within a specific DataTable provided as a parameter.
	 * @param TargetTable The specific DataTable to search in.
	 * @param RowName The unique identifier of the dialogue row.
	 * @param DialogueState Returns the update state for Blueprint flow control.
	 * @param OptionIndex Returns the current option index if already progressed.
	 */
	UFUNCTION(BlueprintCallable, Category = "SC|Dialogue", meta = (BlueprintInternalUseOnly = "true",ExpandEnumAsExecs = "DialogueState"))
	void AddDialogueFromTable(
		UDataTable* TargetTable,
		FName RowName,
		ESCDialogueState& DialogueState,
		int32& OptionIndex);
	
	/**
	 * @param Table 
	 * @param RowName 
	 * @param OutLine 
	 * @return 
	 */
	bool GetDialogueRowData(const UDataTable* Table, FName RowName, FSCDialogueLine& OutLine);
	
	UFUNCTION()
	void UpdateSelectedOption(int32 InDialogueIndex, int32 InOptionIndex);
	
	/** Public reference for the composite table to be used by AddDialogueFromComposite */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SC|Dialogue")
	UCompositeDataTable* DialogueCompositeTable;
	
	UPROPERTY(EditAnywhere, Category = "SC|Dialogue")
	TSubclassOf<USCBaseDialogueWidget> DialogueWidgetClass;
	
	UPROPERTY(EditAnywhere, Category = "SC|Dialogue")
	int32 DialogueWidgetViewportIndex = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SC|Dialogue")
	FText SpeakerName;
	
	UPROPERTY(EditAnywhere, Category = "SC|Dialogue")
	bool bUseAudio;
	
	UPROPERTY(EditAnywhere, Category = "SC|Dialogue")
	bool bUseAnimation;
	
	UPROPERTY(EditAnywhere, Category = "SC|Dialogue")
	FName MontageToPlayMeshTag;
	
	UPROPERTY(EditAnywhere, Category = "SC|Dialogue")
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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTagContainer OwnedGameplayTags;
	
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