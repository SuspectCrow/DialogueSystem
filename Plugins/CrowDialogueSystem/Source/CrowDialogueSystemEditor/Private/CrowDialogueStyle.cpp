#include "CrowDialogueStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"

TSharedPtr<FSlateStyleSet> FCrowDialogueStyle::StyleInstance = nullptr;

void FCrowDialogueStyle::Initialize()
{
	if (!StyleInstance.IsValid())
	{
		StyleInstance = MakeShareable(new FSlateStyleSet(GetStyleSetName()));

		TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("CrowDialogueSystem"));
		if (Plugin.IsValid())
		{
			FString IconPath = Plugin->GetBaseDir() / TEXT("Content/Editor/Slate/CrowDialogueAdd.svg");
			StyleInstance->Set("CrowDialogue.AddDialogue", new FSlateVectorImageBrush(IconPath, FVector2D(16.0f, 16.0f)));
		}

		FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
	}
}

void FCrowDialogueStyle::Shutdown()
{
	if (StyleInstance.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
		StyleInstance.Reset();
	}
}

FName FCrowDialogueStyle::GetStyleSetName()
{
	static FName StyleSetName(TEXT("CrowDialogueStyle"));
	return StyleSetName;
}