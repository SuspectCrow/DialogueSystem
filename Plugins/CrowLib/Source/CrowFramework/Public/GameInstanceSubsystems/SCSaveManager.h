// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/GameInstanceSubsystem.h"


#include "SCSaveManager.generated.h"

class USCSettingsSave;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingChangedDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSaveLoadedDelegate);

UCLASS(BlueprintType)
class CROWFRAMEWORK_API USCSaveManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	FOnSettingChangedDelegate OnSettingChangedDelegate;
	FOnSaveLoadedDelegate OnSaveLoadedDelegate;
	
	UFUNCTION(BlueprintCallable)
	void LoadAll();

	UFUNCTION(BlueprintCallable)
	void SaveAll() const;

	
	UFUNCTION(BlueprintCallable)
	void GetFloatSetting(const FName SettingName, float& OutValue, bool bGetDefault = false) const;
	UFUNCTION(BlueprintCallable)
	void SetFloatSetting(const FName SettingName, const float NewValue) const;
	UFUNCTION(BlueprintCallable)
	void ValidFloatSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault = false) const;

	UFUNCTION(BlueprintCallable)
	void GetBoolSetting(const FName SettingName, bool& OutValue, bool bGetDefault = false) const;
	UFUNCTION(BlueprintCallable)
	void SetBoolSetting(const FName SettingName, const bool NewValue) const;
	UFUNCTION(BlueprintCallable)
	void ValidBoolSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault = false) const;

	UFUNCTION(BlueprintCallable)
	void GetStringSetting(const FName SettingName, FString& OutValue, bool bGetDefault = false) const;
	UFUNCTION(BlueprintCallable)
	void SetStringSetting(const FName SettingName, const FString NewValue) const;
	UFUNCTION(BlueprintCallable)
	void ValidStringSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault = false) const;

	UFUNCTION(BlueprintCallable)
	void GetIntSetting(const FName SettingName, int& OutValue, bool bGetDefault = false) const;
	UFUNCTION(BlueprintCallable)
	void SetIntSetting(const FName SettingName, const int NewValue) const;
	UFUNCTION(BlueprintCallable)
	void ValidIntSetting(const FName SettingName, bool& OutIsValid, bool bGetDefault = false) const;
	
protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	UPROPERTY()
	USCSettingsSave* SettingsSaveObject;

	const FString SettingsSaveSlotName = "SaveSlot_Settings";

	bool bManagerInitialized = false;

	UPROPERTY()
	FTimerHandle InitializeTimerHandle;

public:
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE bool IsInitialized() const { return bManagerInitialized; }
	
};
