// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SCCharacterMovementComponent.generated.h"


class USCBaseStaminaComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CROWFRAMEWORK_API USCCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	USCCharacterMovementComponent();
	
	UFUNCTION(BlueprintCallable)
	void StartSprint();
	
	UFUNCTION(BlueprintCallable)
	void StopSprint();
	
	virtual float GetMaxSpeed() const override;
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool SprintEnabled = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool IncludeStamina = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float WalkSpeed = 400.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(EditCondition="SprintEnabled"))
	float SprintSpeed = 800.f;
	
private:
	UPROPERTY()
	USCBaseStaminaComponent* OwnersStaminaComponent = nullptr;
	
	bool bCanSprint = true;
	
	bool bWantsToSprint = false;
	
	UFUNCTION()
	void OnStaminaDepletedHandler();
	
	UPROPERTY()
	FTimerHandle StaminaDepletedTimerHandle;
	
public:
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE USCBaseStaminaComponent* GetStaminaComponent() const { return OwnersStaminaComponent; };
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE bool BP_IsCrouching() const { return IsCrouching(); };
};
