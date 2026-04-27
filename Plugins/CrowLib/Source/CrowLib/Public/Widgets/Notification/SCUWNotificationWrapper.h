// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "SCUWNotificationWrapper.generated.h"


UCLASS()
class CROWLIB_API USCUWNotificationWrapper : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION()
	void HandleNotification(FName TargetStation, FText Title, FText Message, float Duration);
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class USCUWNotification> NotificationClass;
	
	UPROPERTY(meta=(BindWidget))
	class UVerticalBox* VerticalBox_NotificationWrapper;
	
	UPROPERTY(EditDefaultsOnly)
	FName StationName;
	
private:
	UPROPERTY()
	TArray<class USCUWNotification*> ActiveNotifications;
};
