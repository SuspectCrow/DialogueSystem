// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "SCFLNotificationSystem.h"

#include "Kismet/GameplayStatics.h"
#include "Subsystems/SCNotificationSubsystem.h"

void USCFLNotificationSystem::LaunchNotification(const UObject* WorldContextObject, FName StationName, FText Title, FText Message, float Duration)
{
	if (UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContextObject))
	{
		if (USCNotificationSubsystem* Subsystem = GI->GetSubsystem<USCNotificationSubsystem>())
		{
			Subsystem->BroadcastNotification(StationName, Title, Message, Duration);
		}
	}
}
