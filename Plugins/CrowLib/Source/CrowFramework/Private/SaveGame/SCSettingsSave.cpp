// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "SaveGame/SCSettingsSave.h"

#include "Config/SCDefaultGameSettingsConfig.h"
#include "Legacy/SCLogs.h"


//? FLOAT

bool USCSettingsSave::ValidFloatSetting(const FName SettingName, const bool bGetDefault) const
{
	if (!SettingName.IsValid()) return false;
	return bGetDefault ? CheckFloatDefaultFor(SettingName) : FloatSettings.Contains(SettingName);
}

float USCSettingsSave::GetFloatSetting(const FName SettingName, const bool bGetDefault)
{
	if (!SettingName.IsValid() || (bGetDefault ? !CheckFloatDefaultFor(SettingName) : !FloatSettings.Contains(SettingName))) return -1.f;
	return bGetDefault ? GetFloatDefaultFor(SettingName) : ValidFloatSetting(SettingName) ? FloatSettings[SettingName] : GetFloatDefaultFor(SettingName);
}

void USCSettingsSave::SetFloatSetting(const FName SettingName, const float NewValue)
{
	if (!SettingName.IsValid()) return;
	// if (CheckFloatDefaultFor(SettingName))
	// {
	// 	float Min = 0.f;
	// 	float Max = 1.f;
	// 	GetFloatLimitFor(SettingName, Max, Min);
	// 	FloatSettings[SettingName] = FMath::Clamp(NewValue, Min, Max);
	// 	return;
	// }
	FloatSettings.Add(SettingName, NewValue);
}




//? BOOL

bool USCSettingsSave::ValidBoolSetting(const FName SettingName, const bool bGetDefault) const
{
	if (!SettingName.IsValid()) return false;
	return bGetDefault ? CheckBoolDefaultFor(SettingName) : BoolSettings.Contains(SettingName);
}

bool USCSettingsSave::GetBoolSetting(const FName SettingName, const bool bGetDefault)
{
	if (!SettingName.IsValid() || (bGetDefault ? !CheckBoolDefaultFor(SettingName) : !BoolSettings.Contains(SettingName))) return false;
	return bGetDefault ? GetBoolDefaultFor(SettingName) : ValidBoolSetting(SettingName) ? BoolSettings[SettingName] : GetBoolDefaultFor(SettingName);
}

void USCSettingsSave::SetBoolSetting(const FName SettingName, const bool NewValue)
{
	if (!SettingName.IsValid()) return;
	BoolSettings.Add(SettingName, NewValue);
}




//? STRING

bool USCSettingsSave::ValidStringSetting(const FName SettingName, const bool bGetDefault) const
{
	if (!SettingName.IsValid()) return false;
	return bGetDefault ? CheckStringDefaultFor(SettingName) : StringSettings.Contains(SettingName);
}

FString USCSettingsSave::GetStringSetting(const FName SettingName, const bool bGetDefault)
{
	if (!SettingName.IsValid() || (bGetDefault ? !CheckStringDefaultFor(SettingName) : !StringSettings.Contains(SettingName))) return FString("");
	return bGetDefault ? GetStringDefaultFor(SettingName) : ValidStringSetting(SettingName) ? StringSettings[SettingName] : GetStringDefaultFor(SettingName);
}

void USCSettingsSave::SetStringSetting(const FName SettingName, const FString NewValue)
{
	if (!SettingName.IsValid()) return;
	StringSettings.Add(SettingName, NewValue);
}




//? INT

bool USCSettingsSave::ValidIntSetting(const FName SettingName, const bool bGetDefault) const
{
	if (!SettingName.IsValid()) return false;
	return bGetDefault ? CheckIntDefaultFor(SettingName) : IntSettings.Contains(SettingName);
}

int USCSettingsSave::GetIntSetting(const FName SettingName, const bool bGetDefault)
{
	if (!SettingName.IsValid() || (bGetDefault ? !CheckIntDefaultFor(SettingName) : !IntSettings.Contains(SettingName))) return -1;
	return bGetDefault ? GetIntDefaultFor(SettingName) : ValidIntSetting(SettingName) ? IntSettings[SettingName] : GetIntDefaultFor(SettingName);
}

void USCSettingsSave::SetIntSetting(const FName SettingName, const int NewValue)
{
	if (!SettingName.IsValid()) return;
	// if (CheckIntDefaultFor(SettingName))
	// {
	// 	int Min = 0.f;
	// 	int Max = 1.f;
	// 	GetIntLimitFor(SettingName, Max, Min);
	// 	IntSettings[SettingName] = FMath::Clamp(NewValue, Min, Max);
	// 	return;
	// }
	IntSettings.Add(SettingName, NewValue);
}

const USCDefaultGameSettingsConfig* USCSettingsSave::GameDefaults() const
{
	return GetDefault<USCDefaultGameSettingsConfig>();
}


bool USCSettingsSave::CheckFloatDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return false; };
	
	const auto* D = GameDefaults();
	return D->DefaultFloatSettings.Contains(Key);
}


float USCSettingsSave::GetFloatDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return -1.f; };
	
	const auto* D = GameDefaults();
	if (!D->DefaultFloatSettings.Contains(Key)) return -1.f;
	return D->DefaultFloatSettings[Key];
}

void USCSettingsSave::GetFloatLimitFor(const FName Key, float& OutMin, float& OutMax) const
{
	OutMin = -1.f;
	OutMax = -1.f;
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return; };
	
	const auto* D = GameDefaults();
	if (!D->FloatSettingsLimits.Contains(Key)) return;
	
	OutMin = D->FloatSettingsLimits[Key].X;
	OutMax = D->FloatSettingsLimits[Key].Y;
}




bool USCSettingsSave::CheckBoolDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return false; };
	
	const auto* D = GameDefaults();
	return D->DefaultBoolSettings.Contains(Key);
}


bool USCSettingsSave::GetBoolDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return false; };
	
	const auto* D = GameDefaults();
	if (!D->DefaultBoolSettings.Contains(Key)) return false;
	return D->DefaultBoolSettings[Key];
}




bool USCSettingsSave::CheckStringDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return false; };
	
	const auto* D = GameDefaults();
	return D->DefaultStringSettings.Contains(Key);
}

FString USCSettingsSave::GetStringDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return FString(""); };
	
	const auto* D = GameDefaults();
	if (!D->DefaultStringSettings.Contains(Key)) return FString("");
	return D->DefaultStringSettings[Key];
}




bool USCSettingsSave::CheckIntDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return false; };
	
	const auto* D = GameDefaults();
	return D->DefaultIntSettings.Contains(Key);
}

int USCSettingsSave::GetIntDefaultFor(const FName Key) const
{
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return -1; };
	
	const auto* D = GameDefaults();
	if (!D->DefaultIntSettings.Contains(Key)) return -1;
	return D->DefaultIntSettings[Key];
}

void USCSettingsSave::GetIntLimitFor(const FName Key, int& OutMin, int& OutMax) const
{
	OutMin = -1;
	OutMax = -1;
	if (!GameDefaults()) { UE_LOG(CrowsLog, Error, TEXT("Default Game Settings Config is not valid!")); return; };
	
	const auto* D = GameDefaults();
	if (!D->IntSettingsLimits.Contains(Key)) return;
	
	OutMin = D->IntSettingsLimits[Key].X;
	OutMax = D->IntSettingsLimits[Key].Y;
}



