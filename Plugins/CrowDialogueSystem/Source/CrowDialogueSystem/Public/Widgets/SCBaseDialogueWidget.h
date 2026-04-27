//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/SCBaseDialogueComponent.h"

#include "SCBaseDialogueWidget.generated.h"


class UDynamicEntryBox;
class USCBaseDialogueOptionWidget;
class URichTextBlock;

UCLASS()
class CROWDIALOGUESYSTEM_API USCBaseDialogueWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	/**
	 * @param InDialogueComponentRef 
	 */
	UFUNCTION(BlueprintCallable)
	void InitializeDialogue(USCBaseDialogueComponent* InDialogueComponentRef);
	
	/**
	 * @param DialogueIndex 
	 * @param DialogueLine 
	 */
	UFUNCTION(BlueprintCallable)
	void UpdateDialogueWidget(const int32 DialogueIndex, const FSCDialogueLine& DialogueLine);
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<USCBaseDialogueOptionWidget> DialogueOptionWidget;
	
protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	URichTextBlock* RichText_SpeakerName;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	URichTextBlock* RichText_Dialogue;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	UDynamicEntryBox* EntryBox_Options;
	
private:
	UPROPERTY()
	TWeakObjectPtr<USCBaseDialogueComponent> DialogueComponentRef;
};