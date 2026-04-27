//  Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Widgets/SCBaseDialogueOptionWidget.h"

#include "Components/Button.h"
#include "Components/RichTextBlock.h"
#include "Components/SCBaseDialogueComponent.h"

void USCBaseDialogueOptionWidget::InitializeDialogueOption(
	USCBaseDialogueComponent* InDialogueComponentRef, 
	const FText InOptionText, 
	const int32 InOptionIndex, 
	const int32 InDialogueIndex)
{
	DialogueComponentRef = InDialogueComponentRef;
	OptionText = InOptionText;
	OptionIndex = InOptionIndex;
	DialogueIndex = InDialogueIndex;

	if (RichText_OptionTextBlock && !OptionText.IsEmpty())
	{
		RichText_OptionTextBlock->SetText(OptionText);
	}
}

void USCBaseDialogueOptionWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (Button_DialogueOption)
	{
		Button_DialogueOption->OnClicked.AddUniqueDynamic(this, &ThisClass::OnOptionButtonPressed);
	}
}

void USCBaseDialogueOptionWidget::OnOptionButtonPressed()
{
	if (DialogueComponentRef.IsValid())
	{
		DialogueComponentRef->UpdateSelectedOption(DialogueIndex, OptionIndex);
	}
}
