//  Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "K2Nodes/K2Node_CrowDialogueNode.h"

#include "BlueprintActionDatabaseRegistrar.h"
#include "BlueprintFunctionNodeSpawner.h"
#include "CrowDialogueStyle.h"
#include "CrowDialogueSystem/Public/Components/SCBaseDialogueComponent.h"

void UK2Node_CrowDialogueNode::GetMenuActions(FBlueprintActionDatabaseRegistrar& ActionRegistrar) const
{
	UClass* ActionKey = GetClass();
    
	if (ActionRegistrar.IsOpenForRegistration(ActionKey))
	{
		UClass* TargetClass = USCBaseDialogueComponent::StaticClass();
        
		TArray<FName> FunctionNames = {
			GET_FUNCTION_NAME_CHECKED(USCBaseDialogueComponent, AddDialogueFromComposite),
			GET_FUNCTION_NAME_CHECKED(USCBaseDialogueComponent, AddDialogueFromTable),
			GET_FUNCTION_NAME_CHECKED(USCBaseDialogueComponent, AddDialogue)
		};
        
		for (const FName& FuncName : FunctionNames)
		{
			UFunction* TargetFunction = TargetClass->FindFunctionByName(FuncName);
			if (TargetFunction)
			{
				UBlueprintFunctionNodeSpawner* NodeSpawner = UBlueprintFunctionNodeSpawner::Create(TargetFunction);
				NodeSpawner->NodeClass = ActionKey;
				ActionRegistrar.AddBlueprintAction(ActionKey, NodeSpawner);
			}
		}
	}
}

FLinearColor UK2Node_CrowDialogueNode::GetNodeTitleColor() const
{
	return FLinearColor(0.3529f, 0.1843f, 0.8588f, 1.0f);
}

FSlateIcon UK2Node_CrowDialogueNode::GetIconAndTint(FLinearColor& OutColor) const
{
	OutColor = FLinearColor::White;
	return FSlateIcon(FCrowDialogueStyle::GetStyleSetName(), "CrowDialogue.AddDialogue");
}