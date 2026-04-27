// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Config/SCInputsConfig.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

void USCInputsConfig::InitInputSubsystem(const APlayerController* PlayerController) const
{
	if (!PlayerController) return;

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		if (const UInputMappingContext* Context = GetInputMappingContext(SC_Input_ContextTags::Context_DefaultGameplay))
		{
			Subsystem->ClearAllMappings();
			Subsystem->AddMappingContext(Context, 0);
		}
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Input Subsystem not initialized!"));
}

void USCInputsConfig::ChangeDefaultInputMappingContext(const APlayerController* PlayerController, const FGameplayTag ContextTag) const
{
	if (!PlayerController) return;
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		if (const UInputMappingContext* Context = GetInputMappingContext(ContextTag))
		{
			Subsystem->ClearAllMappings();
			Subsystem->AddMappingContext(GetInputMappingContext(ContextTag), 0);
		}
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Input Input Mapping Context not changed!"));
}

void USCInputsConfig::AddInputMappingContext(const APlayerController* PlayerController, const FGameplayTag ContextTag,const int Priority) const
{
	if (!PlayerController) return;
	
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		if (const UInputMappingContext* Context = GetInputMappingContext(ContextTag))
		{
			Subsystem->AddMappingContext(Context, Priority);
		}
		return;
	}
	UE_LOG(LogTemp, Error, TEXT("Input Input Mapping Context not added!"));
}

const UInputMappingContext* USCInputsConfig::GetInputMappingContext(const FGameplayTag ContextTag) const
{
	if (ContextTag.IsValid() || ContextActions.Contains(ContextTag))
	{
		if (const TSoftObjectPtr<UInputMappingContext>* FoundSoftPtr = ContextActions.Find(ContextTag))
		{
			return FoundSoftPtr->LoadSynchronous();
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Input Mapping Context not found!"));
	}

	return nullptr;
}

const UInputAction* USCInputsConfig::GetNewInputAction(const FGameplayTag ActionTag) const
{
	if (!ActionTag.IsValid()) return nullptr;
	
	if (!NewInputActions.Contains(ActionTag) || !NewInputActions.Find(ActionTag)->InputAction.IsValid()) return nullptr;
	
	if (const FSoftObjectPath* Path = &NewInputActions.Find(ActionTag)->InputAction)
	{
		TSoftObjectPtr<UInputAction> SoftPtr(*Path);
		return SoftPtr.LoadSynchronous();
	}

	return nullptr;
}
