// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "SCBaseSimpleStatusComponent.h"


#include "SCBaseStaminaComponent.generated.h"

class UCharacterMovementComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStaminaDepleted);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CROWFRAMEWORK_API USCBaseStaminaComponent : public USCBaseSimpleStatusComponent
{
	GENERATED_BODY()

public:
	USCBaseStaminaComponent();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(BlueprintAssignable)
	FOnStaminaDepleted OnStaminaDepleted;

	UFUNCTION(BlueprintCallable)
	void StartStaminaDrain();

	UFUNCTION(BlueprintCallable)
	void StopStaminaDrain();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stamina")
	float DrainRate = 20.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stamina")
	float RegenerationRate = 10.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stamina")
	float RegenerationDelay = 1.0f;

private:
	UPROPERTY(Replicated)
	bool bIsDraining = false;
	
	float TimeSinceLastDrain = 0.f;
	
	UPROPERTY()
	APawn* OwnerPawn;
	
	UPROPERTY()
	UCharacterMovementComponent* OwnerMovementComponent;
public:
	
};
