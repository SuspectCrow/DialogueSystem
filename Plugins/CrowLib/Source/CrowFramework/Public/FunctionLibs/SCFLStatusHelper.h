// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SCFLStatusHelper.generated.h"

class USCBaseSimpleStatusComponent;


UCLASS()
class CROWFRAMEWORK_API USCFLStatusHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "SCFL")
	static USCBaseSimpleStatusComponent* GetStatusComponent(AActor* FromActor, FName StatusName);
};
