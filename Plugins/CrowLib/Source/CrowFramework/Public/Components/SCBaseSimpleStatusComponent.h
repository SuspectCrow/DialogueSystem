// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SCBaseSimpleStatusComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCurrentValueChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMaxValueChanged);

UCLASS(ClassGroup=(Custom), Blueprintable, BlueprintType, meta=(BlueprintSpawnableComponent))
class CROWFRAMEWORK_API USCBaseSimpleStatusComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USCBaseSimpleStatusComponent();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintAssignable)
	FOnCurrentValueChanged OnCurrentValueChanged;

	UPROPERTY(BlueprintAssignable)
	FOnMaxValueChanged OnMaxValueChanged;

	UFUNCTION()
	virtual void OnRep_CurrentValue();

	UFUNCTION()
	virtual void OnRep_MaxValue();
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName StatusName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float Default_MaxValue = 100.f;
	
private:
	UPROPERTY(Replicated, ReplicatedUsing=OnRep_CurrentValue) 
	float CurrentValue = 100.f;

	UPROPERTY(ReplicatedUsing=OnRep_MaxValue)
	float MaxValue = 100.f;
	
	bool CanChangeValue = true;
	
	UPROPERTY()
	FTimerHandle WaitTimerHandle;
	
public:
	FORCEINLINE bool HasEnoughValue(const float Value) const { return GetCurrentValue() >= Value; }
	
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE FName GetStatusName() const { return StatusName; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE float GetCurrentValue() const { return CurrentValue; };

	UFUNCTION(BlueprintCallable)
	void SetCurrentValue(const float NewValue, bool WaitAfter = false, float WaitTime = 1.f);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FORCEINLINE float GetMaxValue() const { return MaxValue; };

	UFUNCTION(BlueprintCallable)
	void SetMaxValue(const float NewValue);
};
