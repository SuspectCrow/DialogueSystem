// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Controllers/SCBaseController.h"

#include "Blueprint/UserWidget.h"
#include "Widget/HUD/SCBaseHUD.h"
#include "Widget/HUD/CharacterMenu/SCBaseCharacterMenu.h"

void ASCBaseController::BeginPlay()
{
	Super::BeginPlay();
}

void ASCBaseController::SetPawn(APawn* InPawn)
{
	Super::SetPawn(InPawn);
	
	if (InPawn && IsLocalController() && HUDWidgetClass)
	{
		HUDWidgetRef = Cast<USCBaseHUD>(CreateWidget<USCBaseHUD>(GetWorld(), HUDWidgetClass));
		if (HUDWidgetRef)
		{
			HUDWidgetRef->AddToViewport(10);
			OnHUDInitialized(HUDWidgetRef);
		}
	}
}

void ASCBaseController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
}

void ASCBaseController::OnHUDInitialized_Implementation(USCBaseHUD* HUDRef)
{
	
}

void ASCBaseController::ChangeInputMode(const bool bUIOnly)
{
	FInputModeGameAndUI InputUIMode;
	InputUIMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputUIMode.SetHideCursorDuringCapture(false);
	
	if (bUIOnly) SetInputMode(InputUIMode);
	else SetInputMode(FInputModeGameOnly());

	InputModeUIOnly = bUIOnly;
	
	SetShowMouseCursor(bUIOnly);
}

void ASCBaseController::SetCharacterMenuVisibility(const bool bVisible)
{
	GetSCHUD<USCBaseHUD>()->GetCharacterMenu()->SetCharacterMenuVisibility(bVisible);
	ChangeInputMode(bVisible);
}