// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SCFLNotificationSystem.generated.h"

UCLASS()
class CROWLIB_API USCFLNotificationSystem : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "SC Notification", meta = (WorldContext = "WorldContextObject"))
	static void LaunchNotification(const UObject* WorldContextObject, FName StationName, FText Title, FText Message, float Duration);
protected:

private:
};
