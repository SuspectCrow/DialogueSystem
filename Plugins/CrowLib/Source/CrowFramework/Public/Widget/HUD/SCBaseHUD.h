// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widget/SCBaseUserWidget.h"


#include "SCBaseHUD.generated.h"

class USCBaseCharacterMenu;
/**
 * 
 */
UCLASS()
class CROWFRAMEWORK_API USCBaseHUD : public USCBaseUserWidget
{
	GENERATED_BODY()
public:

protected:
	UPROPERTY(meta=(BindWidget), BlueprintReadOnly)
	USCBaseCharacterMenu* CharacterMenu;

private:

public:
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE USCBaseCharacterMenu* GetCharacterMenu() const { return CharacterMenu; }
};
