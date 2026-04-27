// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "SaveGame/SCSettingsSave.h"
#include "Engine/DeveloperSettings.h"

#include "SCDefaultGameSettingsConfig.generated.h"


UCLASS(Config=Game, DefaultConfig, meta = (DisplayName = "SC Game Settings"))
class CROWFRAMEWORK_API USCDefaultGameSettingsConfig : public UDeveloperSettings
{
	GENERATED_BODY()
public:

	UPROPERTY(Config, EditAnywhere, Category="FloatSettings")
	TMap<FName, float> DefaultFloatSettings = {
		{ SettingsKeys::MouseSensitivity, 0.5f },
		{ SettingsKeys::FOV, 110.f }
	};
	UPROPERTY(Config, EditAnywhere, Category="FloatSettings")
	TMap<FName, FVector2D> FloatSettingsLimits;


	UPROPERTY(Config, EditAnywhere, Category="BoolSettings")
	TMap<FName, bool> DefaultBoolSettings;


	UPROPERTY(Config, EditAnywhere, Category="StringSettings")
	TMap<FName, FString> DefaultStringSettings;


	UPROPERTY(Config, EditAnywhere, Category="IntSettings")
	TMap<FName, int> DefaultIntSettings;
	UPROPERTY(Config, EditAnywhere, Category="IntSettings")
	TMap<FName, FIntPoint> IntSettingsLimits;
};
