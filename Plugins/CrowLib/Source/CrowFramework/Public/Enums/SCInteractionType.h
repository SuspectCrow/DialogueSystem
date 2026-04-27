#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"


#include "SCInteractionType.generated.h"

UENUM(BlueprintType)
enum class ESCInteractionType : uint8
{
	EIT_Primary UMETA(DisplayName="Primary"),
	EIT_Secondary UMETA(DisplayName="Secondary"),
	EIT_Tertiary UMETA(DisplayName="Tertiary"),
	EIT_Quaternary UMETA(DisplayName="Quaternary"),
	EIT_Max UMETA(Hidden)
};
