// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"


#include "SCFLInputHelper.generated.h"


struct FGameplayTag;

UCLASS()
class CROWFRAMEWORK_API USCFLInputHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// UFUNCTION()
	// static void AddInputToMappingContext(UObject* Object, UEnhancedInputComponent* EnhancedInputComponent, const FName InputName);
	
	UFUNCTION()
	static void AddNewInputToMappingContext(UObject* Object, UEnhancedInputComponent* EnhancedInputComponent, const FGameplayTag ActionTag);
};
