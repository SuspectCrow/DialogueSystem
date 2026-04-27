// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Components/SCBaseSimpleStatusComponent.h"

#include "Net/UnrealNetwork.h"


USCBaseSimpleStatusComponent::USCBaseSimpleStatusComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
}

void USCBaseSimpleStatusComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentValue = MaxValue = Default_MaxValue;
}

void USCBaseSimpleStatusComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(USCBaseSimpleStatusComponent, CurrentValue);
	DOREPLIFETIME(USCBaseSimpleStatusComponent, MaxValue);
}

void USCBaseSimpleStatusComponent::SetCurrentValue(const float NewValue, bool WaitAfter, float WaitTime)
{
	if (!GetOwner() || (WaitAfter && !CanChangeValue)) return;
	
	
	if (CanChangeValue)
	{
		CurrentValue = FMath::Clamp(NewValue, 0.f, MaxValue);	
		if (GetOwner()->HasAuthority())
		{
			OnRep_CurrentValue();
		}
		
		OnCurrentValueChanged.Broadcast();
	}
	
	if (WaitAfter)
	{
		CanChangeValue = false;
		GetWorld()->GetTimerManager().SetTimer(WaitTimerHandle, [this, NewValue]()
		{
			CanChangeValue = true;
		}, WaitTime, false);
	}
}

void USCBaseSimpleStatusComponent::SetMaxValue(const float NewValue)
{
	if (!GetOwner()) return;
	
	MaxValue = NewValue;
	if (GetOwner()->HasAuthority())
	{
		OnRep_MaxValue();
	}

	OnMaxValueChanged.Broadcast();
}

void USCBaseSimpleStatusComponent::OnRep_CurrentValue()
{
	OnCurrentValueChanged.Broadcast();
}

void USCBaseSimpleStatusComponent::OnRep_MaxValue()
{
	OnMaxValueChanged.Broadcast();
}


