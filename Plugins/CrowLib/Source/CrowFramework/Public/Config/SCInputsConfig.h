// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"
#include "Tags/SCTags.h"
#include "SCInputsConfig.generated.h"

class UInputMappingContext;

namespace SCInputActionNames
{
	static const FName Move("Move");
	static const FName Look("Look");
	static const FName Jump("Jump");
	static const FName Sprint("Sprint");
	static const FName Crouch("Crouch");
	static const FName Fire("Fire");
	static const FName Aim("Aim");
	static const FName PrimaryInteraction("PrimaryInteraction");
	static const FName SecondaryInteraction("SecondaryInteraction");
	static const FName TertiaryInteraction("TertiaryInteraction");
}

namespace SCInputContextNames
{
	static const FName DefaultGameplay("DefaultGameplay");
	static const FName PauseMenu("PauseMenu");
}

USTRUCT(BlueprintType)
struct FSCInputActions
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Categories="SC.Input.Context"))
	FGameplayTag ContextTag = SC_Input_ContextTags::Context_DefaultGameplay;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(AllowedClasses="InputAction"))
	FSoftObjectPath InputAction;
};

class UInputAction;

UCLASS(Config=Game, DefaultConfig, meta = (DisplayName = "SC Inputs Config"))
class CROWFRAMEWORK_API USCInputsConfig : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	// UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category="InputActions", meta=(AllowedClasses="InputAction"))
	// TMap<FName, FSoftObjectPath> InputActions;
	
	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category="InputActions", meta=(AllowedClasses="InputContextMapping", Categories="SC.Input.Context"))
	TMap<FGameplayTag, TSoftObjectPtr<UInputMappingContext>> ContextActions;
	
	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category="InputActions", meta=(AllowedClasses="InputAction", Categories="SC.Input.Action"))
	TMap<FGameplayTag, FSCInputActions> NewInputActions;

	//! FUNCTIONS

	UFUNCTION(BlueprintCallable)
	void InitInputSubsystem(const APlayerController* PlayerController) const;
	
	UFUNCTION(BlueprintCallable)
	void ChangeDefaultInputMappingContext(const APlayerController* PlayerController, const FGameplayTag ContextTag) const;
	
	UFUNCTION(BlueprintCallable)
	void AddInputMappingContext(const APlayerController* PlayerController, const FGameplayTag ContextTag, const int Priority = 1) const;
	
	//? GETTERS
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	const UInputMappingContext* GetInputMappingContext(const FGameplayTag ContextTag) const;
	
	// UFUNCTION(BlueprintCallable, BlueprintPure)
	// const UInputAction* GetInputAction(FName ActionName) const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	const UInputAction* GetNewInputAction(const FGameplayTag ActionTag) const;
};
