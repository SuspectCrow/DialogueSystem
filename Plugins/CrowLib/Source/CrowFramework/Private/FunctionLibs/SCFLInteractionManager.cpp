// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "FunctionLibs/SCFLInteractionManager.h"

#include "Camera/CameraComponent.h"
#include "Characters/SCBaseCharacter.h"
#include "Kismet/KismetSystemLibrary.h"

void USCFLInteractionManager::LaunchSimpleLineTrace(FHitResult& HitResult, UWorld* World, TArray<AActor*> IgnoredActors, FVector TraceStart, FVector TraceEnd, ECollisionChannel Channel)
{
	if (World)
	{
		FCollisionQueryParams CollisionParams;
		if (IgnoredActors.Num() > 0)
		{
			CollisionParams.AddIgnoredActors(IgnoredActors);
		}
		
		World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, Channel, CollisionParams);

		if (HitResult.bBlockingHit)
		{
			DrawDebugLine(World, TraceStart, HitResult.ImpactPoint, FColor::Green, false, 2.f, 0, 1.f);
			DrawDebugPoint(World, HitResult.ImpactPoint, 6.f, FColor::Green, false, 2.f);
			DrawDebugLine(World, HitResult.ImpactPoint, TraceEnd, FColor::Red, false, 2.f, 0, 1.f);
		}
		else
		{
			DrawDebugLine(World, TraceStart, TraceEnd, FColor::Red, false, 2.f, 0, 1.f);
			DrawDebugPoint(World,TraceEnd, 6.f, FColor::Red, false, 2.f);
		}
	}
}

void USCFLInteractionManager::LaunchInteractionLineTrace(FHitResult& HitResult, const ASCBaseCharacter* Character, ECollisionChannel Channel, float TraceLenght, bool ShowDebug)
{
	if (Character && Character->GetWorld())
	{
		FVector TraceStart = Character->GetMainCameraComponent()->GetComponentLocation();
		FVector TraceEnd = TraceStart + (Character->GetMainCameraComponent()->GetForwardVector() * TraceLenght);
		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(Character);
    		
		Character->GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, Channel, CollisionParams);

		if (ShowDebug)
		{
			DrawInteractionLine(Character->GetWorld(), HitResult, false);
		}
	}
}

void USCFLInteractionManager::DrawInteractionLine(UWorld* InWorld, FHitResult HitResult, bool PrintObjectNameOnScreen)
{
	if (HitResult.bBlockingHit)
	{
		DrawDebugLine(InWorld, HitResult.TraceStart, HitResult.Location, FColor::Green, false, 2.f, 0, 0.5f);
		DrawDebugPoint(InWorld, HitResult.Location, 6.f, FColor::Green, false, 2.f);
		DrawDebugLine(InWorld, HitResult.Location, HitResult.TraceEnd, FColor::Red, false, 2.f, 0, 0.5f);
	}
	else
	{
		DrawDebugLine(InWorld, HitResult.TraceStart, HitResult.TraceEnd, FColor::Red, false, 2.f, 0, 0.5f);
	}
}
