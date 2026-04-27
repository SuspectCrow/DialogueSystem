#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SCUIContextMenuPage.generated.h"

UENUM(BlueprintType)
enum class ESCUIContextMenuPage : uint8
{
	EUICMP_Inventory UMETA(DisplayName="Inventory"),
	EUICMP_Settings UMETA(DisplayName="Settings"),
	EUICMP_Storage UMETA(DisplayName="Storage"),
	
	EUICMP_Max UMETA(Hidden)
};
