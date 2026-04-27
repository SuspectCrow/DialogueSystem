// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "FunctionLibs/SCFLInputHelper.h"

#include "EnhancedInputComponent.h"
#include "Config/SCInputsConfig.h"

// void USCFLInputHelper::AddInputToMappingContext(UObject* Object, UEnhancedInputComponent* EnhancedInputComponent, const FName InputName)
// {
// 	if (const USCInputsConfig* IC = GetDefault<USCInputsConfig>())
// 	{
// 		if (!IC->GetInputAction(InputName)) { UE_LOG(LogTemp, Error, TEXT("%s Input action not valid!"), *InputName.ToString()); return; }
// 		
// 		EnhancedInputComponent->BindAction(IC->GetInputAction(InputName), ETriggerEvent::Triggered, Object, FName(*FString("InputF_" + InputName.ToString())));
// 	}
// }

void USCFLInputHelper::AddNewInputToMappingContext(UObject* Object, UEnhancedInputComponent* EnhancedInputComponent, const FGameplayTag ActionTag)
{
	if (const USCInputsConfig* IC = GetDefault<USCInputsConfig>())
	{
		if (!IC->GetNewInputAction(ActionTag))
		{
			UE_LOG(LogTemp, Error, TEXT("%s Input action not valid!"), *ActionTag.ToString());
			return;
		}
		EnhancedInputComponent->BindAction(IC->GetNewInputAction(ActionTag), ETriggerEvent::Triggered, Object, FName(*FString("InputF_" + ActionTag.GetTagLeafName().ToString())));
	}
}
