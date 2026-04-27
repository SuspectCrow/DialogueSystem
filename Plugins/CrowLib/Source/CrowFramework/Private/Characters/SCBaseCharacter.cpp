// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Characters/SCBaseCharacter.h"

#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "Config/SCInputsConfig.h"
#include "Controllers/SCBaseController.h"
#include "FunctionLibs/SCFLInteractionManager.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameInstanceSubsystems/SCSaveManager.h"
#include "Interfaces/SCInteractionInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Legacy/SCLogs.h"
#include "SaveGame/SCSettingsSave.h"
#include "Widget/HUD/SCBaseGameHUD.h"
#include "Widget/HUD/SCBaseHUD.h"

#include "Components/SCBaseStaminaComponent.h"
#include "FunctionLibs/SCFLInputHelper.h"
#include "Widget/HUD/CharacterMenu/SCBaseCharacterMenu.h"


ASCBaseCharacter::ASCBaseCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<USCCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = true;

	MainSpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	MainSpringArmComponent->SetupAttachment(GetMesh());
	MainSpringArmComponent->bUsePawnControlRotation = true;
	MainSpringArmComponent->TargetArmLength = 0.f;
	MainSpringArmComponent->bUsePawnControlRotation = true;
	MainSpringArmComponent->CameraRotationLagSpeed = 8.f;

	MainCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("MainCameraComponent"));
	MainCameraComponent->SetupAttachment(MainSpringArmComponent);
}

void ASCBaseCharacter::OnSettingsLoaded_Implementation()
{
	float FloatSettingsValue = 0.f;
	bool BoolSettingsValue = false;

	bool IsValidSetting = false;
	
	if (GetMainCameraComponent())
	{	SCSaveManager->ValidFloatSetting(SettingsKeys::FOV, IsValidSetting);
		if (IsValidSetting)
		{
			SCSaveManager->GetFloatSetting(SettingsKeys::FOV, FloatSettingsValue);
			GetMainCameraComponent()->SetFieldOfView(FloatSettingsValue);
		}
	}
	
	InvertMouseX = PlayerGameSettings.BoolSettings.Contains(SettingsKeys::InvertMouseX) ? *PlayerGameSettings.BoolSettings.Find(SettingsKeys::InvertMouseX) : false;
	InvertMouseY = PlayerGameSettings.BoolSettings.Contains(SettingsKeys::InvertMouseY) ? *PlayerGameSettings.BoolSettings.Find(SettingsKeys::InvertMouseY) : false;
}

void ASCBaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	GetDefault<USCInputsConfig>()->InitInputSubsystem(Cast<APlayerController>(GetController()));

	GetWorld()->GetTimerManager().SetTimer(SubsystemCheckTimerHandle, [this]()
	{
		if (auto SaveManager = UGameplayStatics::GetGameInstance(this)->GetSubsystem<USCSaveManager>())
		{
			SCSaveManager = SaveManager;
			if (SaveManager->IsInitialized())
			{
				SaveManager->OnSaveLoadedDelegate.AddDynamic(this, &ASCBaseCharacter::OnSettingsLoaded);
				
				float FloatSettingsValue = 0.f;
				bool BoolSettingsValue = false;

				
				SaveManager->GetFloatSetting(SettingsKeys::MouseSensitivity, FloatSettingsValue, false);
				PlayerGameSettings.FloatSettings.Add(SettingsKeys::MouseSensitivity, FloatSettingsValue);
				
				SaveManager->GetFloatSetting(SettingsKeys::FOV, FloatSettingsValue, false);
				PlayerGameSettings.FloatSettings.Add(SettingsKeys::FOV, FloatSettingsValue);

				SaveManager->GetBoolSetting(SettingsKeys::InvertMouseX, BoolSettingsValue, false);
				PlayerGameSettings.BoolSettings.Add(SettingsKeys::InvertMouseX, BoolSettingsValue);

				SaveManager->GetBoolSetting(SettingsKeys::InvertMouseY, BoolSettingsValue, false);
				PlayerGameSettings.BoolSettings.Add(SettingsKeys::InvertMouseY, BoolSettingsValue);
				
				UE_LOG(CrowsLog, Warning, TEXT("Settings successfully applied."));
				
				GetWorld()->GetTimerManager().ClearTimer(SubsystemCheckTimerHandle);

				OnSettingsLoaded();
			}
		}
	}, 0.01f, false);
}

void ASCBaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (LastFocusedActor)
	{
		ISCInteractionInterface::Execute_OnFocusEnd(LastFocusedActor);
		LastFocusedActor = nullptr;
	}
	
	if (GetSCController() && !GetSCController()->IsInputModeUIOnly())
	{
		FHitResult Hit;
		USCFLInteractionManager::LaunchInteractionLineTrace(Hit, this, ECC_Visibility, 600.f, false);

		if (Hit.bBlockingHit && Hit.GetActor() && Hit.GetActor()->GetClass()->ImplementsInterface(USCInteractionInterface::StaticClass()) && Hit.GetActor()->GetClass()->FindFunctionByName(FName("CanInteractWithType")))
		{
			if (ISCInteractionInterface::Execute_CanInteractWithType(Hit.GetActor(), FName("Primary")) || ISCInteractionInterface::Execute_CanInteractWithType(Hit.GetActor(), FName("Secondary")))
			{
				LastFocusedActor = Hit.GetActor();
				ISCInteractionInterface::Execute_OnFocusStart(Hit.GetActor());
			}
		}
	}
}

void ASCBaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_Move);
		USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_Look);
		USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_Jump);
		USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_Sprint);
		// USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_Crouch);
		USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_PrimaryInteraction);
		// USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, SC_Input_ActionTags::Input_SecondaryInteraction);
		// USCFLInputHelper::AddNewInputToMappingContext(this, EnhancedInputComponent, FGameplayTag::RequestGameplayTag(FName("SC.Input.Action.ContextMenu")));
		
		// FGameplayTag::RequestGameplayTag(FName("SC.Input.ContextMenu"));
	}
}

bool ASCBaseCharacter::CanJumpInternal_Implementation() const
{
	if (ASCBaseController* PC = Cast<ASCBaseController>(GetController()))
	{
		return !PC->IsInputModeUIOnly() && Super::CanJumpInternal_Implementation();
	}
	return Super::CanJumpInternal_Implementation();
}

bool ASCBaseCharacter::CanMoveInternal_Implementation() const
{
	if (ASCBaseController* PC = Cast<ASCBaseController>(GetController()))
	{
		return !PC->IsInputModeUIOnly();
	}
	return true; 
}

bool ASCBaseCharacter::CanLookInternal_Implementation() const
{
	if (ASCBaseController* PC = Cast<ASCBaseController>(GetController()))
	{
		return !PC->IsInputModeUIOnly();
	}
	return true; 
}

void ASCBaseCharacter::InputF_Move(const FInputActionValue& Value)
{
	if (CanMoveInternal())
	{
		const FVector2d DirectionValue = Value.Get<FVector2d>();
		if (GetController() && !DirectionValue.IsZero())
		{
			const FVector ActionValueX = GetActorForwardVector();
			const FVector ActionValueY = GetActorRightVector();
			
			AddMovementInput(ActionValueX, DirectionValue.X);
			AddMovementInput(ActionValueY, DirectionValue.Y);

			OnMovingInputTriggeredDelegate.Broadcast();
		}
	}
}

void ASCBaseCharacter::InputF_Look(const FInputActionValue& Value)
{
	const FVector2d LookAxisValue = Value.Get<FVector2d>();
	if (!LookAxisValue.IsZero())
	{
		if (CanLookInternal())
		{
			float MouseSensitivity = PlayerGameSettings.FloatSettings.Contains(SettingsKeys::MouseSensitivity) ? *PlayerGameSettings.FloatSettings.Find(SettingsKeys::MouseSensitivity) : 0.5f;
			AddControllerYawInput(LookAxisValue.X * (!InvertMouseX ? MouseSensitivity : -MouseSensitivity));
			AddControllerPitchInput(LookAxisValue.Y * (!InvertMouseY ? MouseSensitivity : -MouseSensitivity));
		
			OnLookingInputTriggeredDelegate.Broadcast();
		}
	}
}

void ASCBaseCharacter::InputF_Jump(const FInputActionValue& Value)
{

	if (GetCharacterMovement() && GetCharacterMovement()->IsCrouching())
	{
		UnCrouch();
		return;
	}
	
	if (CanJumpInternal())
	{
		Jump();
		OnJumpInputTriggeredDelegate.Broadcast(true);
	}
	
}

void ASCBaseCharacter::InputF_Sprint(const FInputActionValue& Value)
{
	const bool bIsDown = Value.Get<bool>();

	if (USCCharacterMovementComponent* MovementComponent =  GetSCCharacterMovement())
	{
		if (bIsDown)
		{
			MovementComponent->StartSprint(); 
		}
		else
		{
			MovementComponent->StopSprint();
		}
		
		SRV_Sprint(bIsDown);
	}
}

void ASCBaseCharacter::SRV_Sprint_Implementation(bool bIsSprinting)
{
	if (USCCharacterMovementComponent* MovementComponent = GetSCCharacterMovement())
	{
		if (bIsSprinting)
		{
			MovementComponent->StartSprint();
		}
		else
		{
			MovementComponent->StopSprint();
		}
	}

	if (USCBaseStaminaComponent* StaminaComp = GetStaminaComponent())
	{
		if (bIsSprinting)
		{
			StaminaComp->StartStaminaDrain();
		}
		else
		{
			StaminaComp->StopStaminaDrain();
		}
	}
}

void ASCBaseCharacter::InputF_Crouch(const FInputActionValue& Value)
{
	if (IsCrouched()) UnCrouch();
	else Crouch();
}


void ASCBaseCharacter::InputF_PrimaryInteraction(const FInputActionValue& Value)
{
	const bool bIsDown = Value.Get<bool>();
	
	if (!GetSCController()) return;
	
	if (!GetSCController()->IsInputModeUIOnly())
	{
		if (bIsDown)
		{
			FHitResult Hit;
			USCFLInteractionManager::LaunchInteractionLineTrace(Hit, this, ECC_Visibility, 600.f, false);

			if (Hit.bBlockingHit && Hit.GetActor() && Hit.GetActor()->GetClass()->ImplementsInterface(USCInteractionInterface::StaticClass()) && Hit.GetActor()->GetClass()->FindFunctionByName(FName("CanInteractWithType")))
			{
				if (ISCInteractionInterface::Execute_CanInteractWithType(Hit.GetActor(), FName("Primary")))
				{
					ISCInteractionInterface::Execute_Interact(Hit.GetActor(), this, FName("Primary"));
				}
			}

			OnPrimaryInteractionInputTriggeredDelegate.Broadcast(true);
		}
		else
		{
			OnPrimaryInteractionInputTriggeredDelegate.Broadcast(false);
			return;
		}
	}
}

float ASCBaseCharacter::CalculateDirection()
{
	FRotator AimRotation = GetBaseAimRotation();
	FRotator MovementRotation = UKismetMathLibrary::MakeRotFromX(GetVelocity());
	return UKismetMathLibrary::NormalizedDeltaRotator(MovementRotation, AimRotation).Yaw;
}

USCCharacterMovementComponent* ASCBaseCharacter::GetSCCharacterMovement() const
{
	return Cast<USCCharacterMovementComponent>(GetMovementComponent());
}

ASCBaseController* ASCBaseCharacter::GetSCController() const
{
	if (ASCBaseController* PC = Cast<ASCBaseController>(GetController()))
		return PC;

	return nullptr;
}

USCBaseStaminaComponent* ASCBaseCharacter::GetStaminaComponent() const
{
	if (USCBaseStaminaComponent* StaminaComponent = GetComponentByClass<USCBaseStaminaComponent>())
	{
		return StaminaComponent;
	}
	return nullptr;
}