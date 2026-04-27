// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "GameInstanceSubsystems/SCSaveManager.h"

#include "Kismet/GameplayStatics.h"
#include "SaveGame/SCSettingsSave.h"


void USCSaveManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	LoadAll();
}

void USCSaveManager::LoadAll()
{
	if (!UGameplayStatics::DoesSaveGameExist(SettingsSaveSlotName, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Save slot '%s' not found. Creating new one."), *SettingsSaveSlotName);

		SettingsSaveObject = Cast<USCSettingsSave>(UGameplayStatics::CreateSaveGameObject(USCSettingsSave::StaticClass()));
		if (!UGameplayStatics::SaveGameToSlot(SettingsSaveObject, SettingsSaveSlotName, 0))
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to save new save slot!"));
			return;
		}
	}

	FAsyncLoadGameFromSlotDelegate LoadSaveFromSlot;
	LoadSaveFromSlot.BindLambda([this](const FString& SlotName, const int32 UserIndex, USaveGame* LoadedGame)
	{
		SettingsSaveObject = Cast<USCSettingsSave>(LoadedGame);
		if (!SettingsSaveObject)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to load or cast save object from slot '%s'"), *SlotName);
		}
		bManagerInitialized = true;
	});
	UGameplayStatics::AsyncLoadGameFromSlot(SettingsSaveSlotName, 0, LoadSaveFromSlot);
	
}

void USCSaveManager::SaveAll() const
{
	UGameplayStatics::SaveGameToSlot(SettingsSaveObject, SettingsSaveSlotName, 0);
	UGameplayStatics::LoadGameFromSlot(SettingsSaveSlotName, 0);
	// OnSettingChangedDelegate.Broadcast();
}

void USCSaveManager::GetFloatSetting(const FName SettingName, float& OutValue, const bool bGetDefault) const
{
	OutValue = -1.f;
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	
	if (!SettingName.IsValid()) return;
	if (bGetDefault && !SettingsSaveObject->ValidFloatSetting(SettingName, true)) return;

	if (!bGetDefault && !SettingsSaveObject->ValidFloatSetting(SettingName, false))
	{
		OutValue = SettingsSaveObject->GetFloatSetting(SettingName, true);
		return;
	}

	OutValue = SettingsSaveObject->GetFloatSetting(SettingName, bGetDefault);
}

void USCSaveManager::SetFloatSetting(const FName SettingName, const float NewValue) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }

	SettingsSaveObject->SetFloatSetting(SettingName, NewValue);
	
	UGameplayStatics::SaveGameToSlot(SettingsSaveObject, SettingsSaveSlotName, 0);
	OnSaveLoadedDelegate.Broadcast();
}

void USCSaveManager::ValidFloatSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	OutIsValid = SettingsSaveObject->ValidFloatSetting(SettingName, bGetDefault);
}

void USCSaveManager::GetBoolSetting(const FName SettingName, bool& OutValue, bool bGetDefault) const
{
	OutValue = false;
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	
	if (!SettingName.IsValid()) return;
	if (bGetDefault && !SettingsSaveObject->ValidBoolSetting(SettingName, true)) return;

	if (!bGetDefault && !SettingsSaveObject->ValidBoolSetting(SettingName, false))
	{
		OutValue = SettingsSaveObject->GetBoolSetting(SettingName, true);
		return;
	}

	OutValue = SettingsSaveObject->GetBoolSetting(SettingName, bGetDefault);
}

void USCSaveManager::SetBoolSetting(const FName SettingName, const bool NewValue) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }

	SettingsSaveObject->SetBoolSetting(SettingName, NewValue);
	
	UGameplayStatics::SaveGameToSlot(SettingsSaveObject, SettingsSaveSlotName, 0);
	OnSaveLoadedDelegate.Broadcast();
}

void USCSaveManager::ValidBoolSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	OutIsValid = SettingsSaveObject->ValidBoolSetting(SettingName, bGetDefault);
}


void USCSaveManager::GetStringSetting(const FName SettingName, FString& OutValue, bool bGetDefault) const
{
	OutValue = FString("");
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	
	if (!SettingName.IsValid()) return;
	if (bGetDefault && !SettingsSaveObject->ValidStringSetting(SettingName, true)) return;

	if (!bGetDefault && !SettingsSaveObject->ValidStringSetting(SettingName, false))
	{
		OutValue = SettingsSaveObject->GetStringSetting(SettingName, true);
		return;
	}

	OutValue = SettingsSaveObject->GetStringSetting(SettingName, bGetDefault);
}

void USCSaveManager::SetStringSetting(const FName SettingName, const FString NewValue) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }

	SettingsSaveObject->SetStringSetting(SettingName, NewValue);
	
	UGameplayStatics::SaveGameToSlot(SettingsSaveObject, SettingsSaveSlotName, 0);
	OnSaveLoadedDelegate.Broadcast();
}

void USCSaveManager::ValidStringSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	OutIsValid = SettingsSaveObject->ValidStringSetting(SettingName, bGetDefault);
}


void USCSaveManager::GetIntSetting(const FName SettingName, int& OutValue, bool bGetDefault) const
{
	OutValue = -1;
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	
	if (!SettingName.IsValid()) return;
	if (bGetDefault && !SettingsSaveObject->ValidIntSetting(SettingName, true)) return;

	if (!bGetDefault && !SettingsSaveObject->ValidIntSetting(SettingName, false))
	{
		OutValue = SettingsSaveObject->GetIntSetting(SettingName, true);
		return;
	}

	OutValue = SettingsSaveObject->GetIntSetting(SettingName, bGetDefault);
}

void USCSaveManager::SetIntSetting(const FName SettingName, const int NewValue) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }

	SettingsSaveObject->SetIntSetting(SettingName, NewValue);
	
	UGameplayStatics::SaveGameToSlot(SettingsSaveObject, SettingsSaveSlotName, 0);
	OnSaveLoadedDelegate.Broadcast();
}

void USCSaveManager::ValidIntSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault) const
{
	if (!SettingsSaveObject) { UE_LOG(LogTemp, Error, TEXT(" SettingsSaveObject not valid for %s !"), *SettingName.ToString()); return; }
	OutIsValid = SettingsSaveObject->ValidIntSetting(SettingName, bGetDefault);
}
