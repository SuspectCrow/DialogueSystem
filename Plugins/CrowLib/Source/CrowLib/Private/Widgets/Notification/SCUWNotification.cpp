// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Widgets/Notification/SCUWNotification.h"

#include "CommonRichTextBlock.h"
#include "CommonTextBlock.h"

void USCUWNotification::InitNotification(const FText& Title, const FText& Message, float Duration)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(NotificationLifetimeHandle, FTimerDelegate::CreateLambda([this]
		{
			OnNotificationExpired();	
		}), Duration, false, -1.f);
	}
	
	OnNotificationInitialized();
	
	if (CTextBlock_Title)
	{
		CTextBlock_Title->SetText(Title);
	}
	
	if (CRichTextBlock_Message)
	{
		CRichTextBlock_Message->SetText(Message);
	}
}

void USCUWNotification::OnNotificationInitialized_Implementation()
{
	
}

void USCUWNotification::OnNotificationExpired_Implementation()
{
	
}
