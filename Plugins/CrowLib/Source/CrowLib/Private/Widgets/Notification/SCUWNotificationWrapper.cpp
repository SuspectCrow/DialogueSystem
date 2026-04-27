// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Widgets/Notification/SCUWNotificationWrapper.h"

#include "Components/VerticalBox.h"
#include "Subsystems/SCNotificationSubsystem.h"
#include "Widgets/Notification/SCUWNotification.h"

void USCUWNotificationWrapper::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USCNotificationSubsystem* Subsystem = GI->GetSubsystem<USCNotificationSubsystem>())
		{
			Subsystem->OnNotificationReceived.AddDynamic(this, &USCUWNotificationWrapper::HandleNotification);
		}
	}
}

void USCUWNotificationWrapper::NativeDestruct()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (USCNotificationSubsystem* Subsystem = GI->GetSubsystem<USCNotificationSubsystem>())
		{
			Subsystem->OnNotificationReceived.RemoveDynamic(this, &USCUWNotificationWrapper::HandleNotification);
		}
	}

	Super::NativeDestruct();
}

void USCUWNotificationWrapper::HandleNotification(FName TargetStation, FText Title, FText Message, float Duration)
{
	if (TargetStation.IsNone() || TargetStation == this->StationName)
	{
		if (NotificationClass && VerticalBox_NotificationWrapper)
		{
			USCUWNotification* NewNotification = CreateWidget<USCUWNotification>(this, NotificationClass);
			
			if (NewNotification)
			{
				NewNotification->InitNotification(Title, Message, Duration);
				VerticalBox_NotificationWrapper->AddChild(NewNotification);
			}
		}
	}
}
