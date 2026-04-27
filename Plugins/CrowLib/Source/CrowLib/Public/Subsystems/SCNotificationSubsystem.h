// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SCNotificationSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnSCNotificationReceived, FName, TargetStation, FText, Title, FText, Message, float, Duration);

UCLASS()
class CROWLIB_API USCNotificationSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Notification")
	FOnSCNotificationReceived OnNotificationReceived;
	
	UFUNCTION(BlueprintCallable, Category = "Notification")
	void BroadcastNotification(FName TargetStation, FText Title, FText Message, float Duration)
	{
		if (OnNotificationReceived.IsBound())
		{
			OnNotificationReceived.Broadcast(TargetStation, Title, Message, Duration);
		}
	}
protected:

private:
};
