//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "K2Node_CallFunction.h"


#include "K2Node_CrowDialogueNode.generated.h"

/**
 * 
 */
UCLASS()
class CROWDIALOGUESYSTEMEDITOR_API UK2Node_CrowDialogueNode : public UK2Node_CallFunction
{
	GENERATED_BODY()
public:

	/**
	 * @param ActionRegistrar
	 */
	virtual void GetMenuActions(FBlueprintActionDatabaseRegistrar& ActionRegistrar) const override;
	
	/**
	 * @return FLinearColor
	 */
	virtual FLinearColor GetNodeTitleColor() const override;

	/**
	 * @param OutColor
	 * @return FSlateIcon
	 */
	virtual FSlateIcon GetIconAndTint(FLinearColor& OutColor) const override;
};
