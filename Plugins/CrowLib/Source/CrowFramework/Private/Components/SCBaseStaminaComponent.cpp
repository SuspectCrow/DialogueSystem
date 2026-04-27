// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Components/SCBaseStaminaComponent.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"


USCBaseStaminaComponent::USCBaseStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
	StatusName = FName("Stamina");
	Default_MaxValue = 100.f;
	
	SetIsReplicatedByDefault(true);
}

void USCBaseStaminaComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(USCBaseStaminaComponent, bIsDraining);
}

void USCBaseStaminaComponent::BeginPlay()
{
	Super::BeginPlay();

	TimeSinceLastDrain = 0.f;
	
	if (APawn* Owner = Cast<APawn>(GetOwner()))
	{
		OwnerPawn = Owner;
		OwnerMovementComponent = OwnerPawn->FindComponentByClass<UCharacterMovementComponent>();
	}
}

void USCBaseStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!OwnerPawn || !OwnerPawn->HasAuthority()) return;
	
	if (bIsDraining && OwnerMovementComponent && !OwnerMovementComponent->Velocity.IsNearlyZero(.1f))
	{
		
		float NewValue = GetCurrentValue() - DrainRate * DeltaTime;
		SetCurrentValue(NewValue);
		TimeSinceLastDrain = 0.f;
		
		if (NewValue <= 0.f)
		{
			OnStaminaDepleted.Broadcast();
			bIsDraining = false;
		}
	}
	else
	{
		TimeSinceLastDrain += DeltaTime;
		
		if (TimeSinceLastDrain >= RegenerationDelay)
		{
			SetCurrentValue(GetCurrentValue() + RegenerationRate * DeltaTime);
		}
	}
}

void USCBaseStaminaComponent::StartStaminaDrain()
{
	bIsDraining = true;
	TimeSinceLastDrain = 0.f;
}

void USCBaseStaminaComponent::StopStaminaDrain()
{
	bIsDraining = false;
	TimeSinceLastDrain = 0.f;
}

