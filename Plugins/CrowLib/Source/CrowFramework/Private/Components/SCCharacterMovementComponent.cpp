// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Components/SCCharacterMovementComponent.h"

#include "Components/SCBaseStaminaComponent.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"


USCCharacterMovementComponent::USCCharacterMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void USCCharacterMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		if (IncludeStamina)
		{
			if (USCBaseStaminaComponent* StaminaComponent = Character->GetComponentByClass<USCBaseStaminaComponent>())
			{
				OwnersStaminaComponent = StaminaComponent;
			}
			else
			{
				OwnersStaminaComponent = NewObject<USCBaseStaminaComponent>(Character, USCBaseStaminaComponent::StaticClass(), TEXT("StaminaComponent"));
				if (OwnersStaminaComponent)
				{
					OwnersStaminaComponent->RegisterComponent();
				}
			}
			
			if (OwnersStaminaComponent)
			{
				OwnersStaminaComponent->OnStaminaDepleted.AddDynamic(this, &USCCharacterMovementComponent::OnStaminaDepletedHandler);
			}
		}
	}
}

void USCCharacterMovementComponent::OnStaminaDepletedHandler()
{
	bCanSprint = false;
	if (OwnersStaminaComponent)
	{
		OwnersStaminaComponent->StopStaminaDrain();
	}
	
	GetWorld()->GetTimerManager().SetTimer(StaminaDepletedTimerHandle, [this]()
	{
		bCanSprint = true;
	}, 1.5f, false);
}

void USCCharacterMovementComponent::StartSprint()
{
	bWantsToSprint = true;
	
	if (OwnersStaminaComponent && SprintEnabled && bCanSprint && !IsCrouching())
	{
		OwnersStaminaComponent->StartStaminaDrain();
	}
}

void USCCharacterMovementComponent::StopSprint()
{
	bWantsToSprint = false;
	
	if (OwnersStaminaComponent)
	{
		OwnersStaminaComponent->StopStaminaDrain();
	}
}

float USCCharacterMovementComponent::GetMaxSpeed() const
{
	float Result = WalkSpeed;
	
	if (SprintEnabled && bWantsToSprint && bCanSprint && !IsCrouching())
	{
		Result = SprintSpeed;
	}
	
	if (IsCrouching())
	{
		return MaxWalkSpeedCrouched;
	}
	
	return Result;
}

