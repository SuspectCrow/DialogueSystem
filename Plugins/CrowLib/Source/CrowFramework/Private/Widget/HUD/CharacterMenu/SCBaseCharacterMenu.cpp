// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Widget/HUD/CharacterMenu/SCBaseCharacterMenu.h"

#include "Components/WidgetSwitcher.h"

void USCBaseCharacterMenu::SetCharacterMenuVisibility(const bool bVisible)
{
	SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void USCBaseCharacterMenu::ChangePageSpecifically(const ESCUIContextMenuPage NewPage)
{
	if (!WidgetPageSwitcher) return;

	CurrentPage = NewPage;
	int32 PageIndex = static_cast<int32>(NewPage);
	WidgetPageSwitcher->SetActiveWidgetIndex(PageIndex);
}