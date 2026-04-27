// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Controllers/SCController.h"

#include "Widget/HUD/SCBaseHUD.h"
#include "Widget/HUD/CharacterMenu/SCBaseCharacterMenu.h"

bool ASCController::IsCharacterMenuVisible() const
{
	return GetSCHUD<USCBaseHUD>()->GetCharacterMenu()->IsVisible();
}

void ASCController::BeginPlay()
{
	Super::BeginPlay();

	ChangeInputMode(false);
}