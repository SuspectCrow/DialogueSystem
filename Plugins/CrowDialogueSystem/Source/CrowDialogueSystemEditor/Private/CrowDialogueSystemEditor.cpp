#include "CrowDialogueSystemEditor.h"

#include "CrowDialogueStyle.h"

#define LOCTEXT_NAMESPACE "FCrowDialogueSystemEditorModule"

void FCrowDialogueSystemEditorModule::StartupModule()
{
	FCrowDialogueStyle::Initialize();
}

void FCrowDialogueSystemEditorModule::ShutdownModule()
{
	FCrowDialogueStyle::Shutdown();
}

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FCrowDialogueSystemEditorModule, CrowDialogueSystemEditor)