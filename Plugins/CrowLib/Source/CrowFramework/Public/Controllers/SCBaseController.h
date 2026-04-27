// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "FunctionLibs/SCFLDebugLibrary.h"
#include "GameFramework/PlayerController.h"
#include "Legacy/SCLogs.h"
#include "Widget/HUD/SCBaseHUD.h"


#include "SCBaseController.generated.h"

// class USCBaseStorageComponent;
class USCBaseHUD;

UCLASS()
class CROWFRAMEWORK_API ASCBaseController : public APlayerController
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintNativeEvent)
	void OnHUDInitialized(USCBaseHUD* HUDRef);
	virtual void OnHUDInitialized_Implementation(USCBaseHUD* HUDRef);
	
	
	UFUNCTION(BlueprintCallable)
	void ChangeInputMode(const bool bUIOnly);

	UFUNCTION(BlueprintCallable)
	void SetCharacterMenuVisibility(const bool bVisible);
	
protected:
	virtual void BeginPlay() override;
	
	virtual void SetPawn(APawn* InPawn) override;

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> HUDWidgetClass;
	
private:
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(CompactNodeTitle="Get SC HUD"))
	FORCEINLINE USCBaseHUD* BP_GetSCHUD() const { return HUDWidgetRef; };
	
	bool InputModeUIOnly = false;

	UPROPERTY()
	USCBaseHUD* HUDWidgetRef;
	
public:
	template <typename THUD>
	THUD* GetSCHUD() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(CompactNodeTitle="Is Input Mode UI Only"))
	bool IsInputModeUIOnly() const { return InputModeUIOnly; };
};

template <typename THUD>
THUD* ASCBaseController::GetSCHUD() const
{
	return Cast<THUD>(HUDWidgetRef);
}