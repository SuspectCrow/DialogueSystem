// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"

#include "SCSettingsSave.generated.h"

class USCDefaultGameSettingsConfig;

namespace SettingsKeys
{
	//! Controller Settings
	static const FName MouseSensitivity("MouseSensitivity");
	static const FName InvertMouseX("InvertMouseX");
	static const FName InvertMouseY("InvertMouseY");

	//! View Settings
	static const FName ColourBlindMode("ColourBlindMode");
	static const FName FOV("FOV");

	//! Volume Settings
	static const FName MasterVolume("MasterVolume");
	static const FName SFXVolume("SFXVolume");
	static const FName MusicVolume("MusicVolume");
}

UCLASS()
class CROWFRAMEWORK_API USCSettingsSave : public USaveGame
{
	GENERATED_BODY()

public:
	bool ValidFloatSetting(const FName SettingName, const bool bGetDefault = false) const;
	float GetFloatSetting(const FName SettingName, const bool bGetDefault = false);
	void SetFloatSetting(FName SettingName, const float NewValue);

	bool ValidBoolSetting(const FName SettingName, const bool bGetDefault = false) const;
	bool GetBoolSetting(const FName SettingName, const bool bGetDefault = false);
	void SetBoolSetting(const FName SettingName, const bool NewValue);

	bool ValidStringSetting(const FName SettingName, const bool bGetDefault = false) const;
	FString GetStringSetting(const FName SettingName, const bool bGetDefault = false);
	void SetStringSetting(const FName SettingName, const FString NewValue);

	bool ValidIntSetting(const FName SettingName, const bool bGetDefault = false) const;
	int GetIntSetting(const FName SettingName, const bool bGetDefault = false);
	void SetIntSetting(const FName SettingName, const int NewValue);

	
protected:
	

private:
	const USCDefaultGameSettingsConfig* GameDefaults() const;
	
	bool CheckFloatDefaultFor(const FName Key) const;
	float GetFloatDefaultFor(const FName Key) const;
	void GetFloatLimitFor(const FName Key, float& OutMin, float& OutMax) const;

	bool CheckBoolDefaultFor(const FName Key) const;
	bool GetBoolDefaultFor(const FName Key) const;

	bool CheckStringDefaultFor(const FName Key) const;
	FString GetStringDefaultFor(const FName Key) const;

	bool CheckIntDefaultFor(const FName Key) const;
	int GetIntDefaultFor(const FName Key) const;
	void GetIntLimitFor(const FName Key, int& OutMin, int& OutMax) const;

	
	UPROPERTY()
	TMap<FName, float> FloatSettings;

	UPROPERTY()
	TMap<FName, bool> BoolSettings;
	
	UPROPERTY()
	TMap<FName, FString> StringSettings;
	
	UPROPERTY()
	TMap<FName, int> IntSettings;
};
