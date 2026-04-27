//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"


#include "SCBaseDialogueOptionWidget.generated.h"

class USCBaseDialogueComponent;
class URichTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class CROWDIALOGUESYSTEM_API USCBaseDialogueOptionWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void InitializeDialogueOption(USCBaseDialogueComponent* InDialogueComponentRef, FText InOptionText, int32 InOptionIndex, int32 InDialogueIndex);

	UPROPERTY(BlueprintReadOnly, meta=(ExposeOnSpawn))
	TWeakObjectPtr<USCBaseDialogueComponent> DialogueComponentRef;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ExposeOnSpawn))
	FText OptionText;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ExposeOnSpawn))
	int32 OptionIndex;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ExposeOnSpawn))
	int32 DialogueIndex;


protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	UButton* Button_DialogueOption;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	URichTextBlock* RichText_OptionTextBlock;
	
private:
	UFUNCTION()
	void OnOptionButtonPressed();

};
