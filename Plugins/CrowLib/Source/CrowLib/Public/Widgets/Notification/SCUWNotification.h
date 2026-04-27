// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"

#include "SCUWNotification.generated.h"

class UCommonTextBlock;
class UCommonRichTextBlock;

UCLASS()
class CROWLIB_API USCUWNotification : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void InitNotification(const FText& Title, const FText& Message, float Duration = 5.f);

protected:
	UPROPERTY(meta=(BindWidget), BlueprintReadOnly)
	UCommonTextBlock* CTextBlock_Title;
	
	UPROPERTY(meta=(BindWidget), BlueprintReadOnly)
	UCommonRichTextBlock* CRichTextBlock_Message;
	
	UFUNCTION(BlueprintNativeEvent)
	void OnNotificationInitialized();
	
	UFUNCTION(BlueprintNativeEvent)
	void OnNotificationExpired();
	
private:
	UPROPERTY()
	FTimerHandle NotificationLifetimeHandle;
};
