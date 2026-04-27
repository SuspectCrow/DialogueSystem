// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Structers/SCPlayerGameSettings.h"
#include "Components/SCCharacterMovementComponent.h"

#include "SCBaseCharacter.generated.h"

class USCBaseStaminaComponent;
class USCSaveManager;
class USaveGame;
class ASCBaseController;
class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMovingInputTriggeredDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLookingInputTriggeredDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJumpInputTriggeredDelegate, bool, IsDown);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSprintInputTriggeredDelegate, bool, IsDown);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCrouchInputTriggeredDelegate, bool, IsDown);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPrimaryInteractionInputTriggeredDelegate, bool, IsDown);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSecondaryInteractionInputTriggeredDelegate, bool, IsDown);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnContextMenuInputTriggeredDelegate, bool, IsDown);

UCLASS()
class CROWFRAMEWORK_API ASCBaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASCBaseCharacter(const FObjectInitializer& ObjectInitializer);
	
	FOnMovingInputTriggeredDelegate OnMovingInputTriggeredDelegate;
	FOnLookingInputTriggeredDelegate OnLookingInputTriggeredDelegate;
	FOnJumpInputTriggeredDelegate OnJumpInputTriggeredDelegate;
	FOnSprintInputTriggeredDelegate OnSprintInputTriggeredDelegate;
	FOnCrouchInputTriggeredDelegate OnCrouchInputTriggeredDelegate;
	FOnPrimaryInteractionInputTriggeredDelegate OnPrimaryInteractionInputTriggeredDelegate;
	FOnSecondaryInteractionInputTriggeredDelegate OnSecondaryInteractionInputTriggeredDelegate;
	FOnContextMenuInputTriggeredDelegate OnContextMenuInputTriggeredDelegate;

	
	UFUNCTION(BlueprintNativeEvent, Category=CrowLib)
	void OnSettingsLoaded();
	virtual void OnSettingsLoaded_Implementation();

	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


protected:
	virtual void BeginPlay() override;
	
	// virtual void OnSettingsLoaded();

	//! STATE CHECK FUNCTIONS
	
	UFUNCTION(BlueprintCallable)
	float CalculateDirection();

	//! COMPONENTS
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess))
	USpringArmComponent* MainSpringArmComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(AllowPrivateAccess))
	UCameraComponent* MainCameraComponent;
	
	//! OVERRIDES
	
	virtual bool CanJumpInternal_Implementation() const override;
	
	UFUNCTION(BlueprintNativeEvent, Category=Character, meta=(DisplayName="CanMove"))
	bool CanMoveInternal() const;
	virtual bool CanMoveInternal_Implementation() const;
	
	UFUNCTION(BlueprintNativeEvent, Category=Character, meta=(DisplayName="CanLook"))
	bool CanLookInternal() const;
	virtual bool CanLookInternal_Implementation() const;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bStaminaEnabled = true;

private:
	UFUNCTION()
	void InputF_Move(const FInputActionValue& Value);

	UFUNCTION()
	void InputF_Look(const FInputActionValue& Value);

	UFUNCTION()
	void InputF_Jump(const FInputActionValue& Value);

	UFUNCTION()
	void InputF_Sprint(const FInputActionValue& Value);

	UFUNCTION()
	void InputF_Crouch(const FInputActionValue& Value);

	UFUNCTION()
	void InputF_PrimaryInteraction(const FInputActionValue& Value);
	
	//! Repliacation
	
	UFUNCTION(Server, Reliable)
	void SRV_Sprint(bool bIsSprinting);
	
	//! Player Settings

	UPROPERTY()
	FTimerHandle SubsystemCheckTimerHandle;

	UPROPERTY()
	FTimerHandle CommonTimerHandle;

	UPROPERTY()
	FSCPlayerGameSettings PlayerGameSettings;
	
	bool InvertMouseX = false;
	bool InvertMouseY = false;

	//! Event Handlers

	UPROPERTY()
	AActor* LastFocusedActor = nullptr;

	//! References

	UPROPERTY()
	USCSaveManager* SCSaveManager;

public:
	FORCEINLINE UCameraComponent* GetMainCameraComponent() const { return MainCameraComponent; }
	
	UFUNCTION(BlueprintCallable, Category = "Movement")
	USCCharacterMovementComponent* GetSCCharacterMovement() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	ASCBaseController* GetSCController() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	USCBaseStaminaComponent* GetStaminaComponent() const;
};