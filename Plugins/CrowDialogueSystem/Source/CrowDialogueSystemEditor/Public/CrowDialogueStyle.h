#pragma once

#include "CoreMinimal.h"
#include "Styling/SlateStyle.h"

class FCrowDialogueStyle
{
public:

	/**
	 * */
	static void Initialize();

	/**
	 * */
	static void Shutdown();

	/**
	 * @return FName
	 */
	static FName GetStyleSetName();

private:
	static TSharedPtr<FSlateStyleSet> StyleInstance;
};