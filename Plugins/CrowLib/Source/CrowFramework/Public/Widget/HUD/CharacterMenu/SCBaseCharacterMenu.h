// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Enums/UI/SCUIContextMenuPage.h"
#include "Widget/SCBaseUserWidget.h"


#include "SCBaseCharacterMenu.generated.h"


class UWidgetSwitcher;

UCLASS()
class CROWFRAMEWORK_API USCBaseCharacterMenu : public USCBaseUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void RefreshCharacterMenu();

	UFUNCTION(BlueprintCallable)
	void SetCharacterMenuVisibility(const bool bVisible);

	UFUNCTION(BlueprintCallable)
	void ChangePageSpecifically(const ESCUIContextMenuPage NewPage);
	
protected:
	UPROPERTY(meta=(BindWidget), BlueprintReadOnly)
	UWidgetSwitcher* WidgetPageSwitcher;
	
private:
	ESCUIContextMenuPage CurrentPage;
};
