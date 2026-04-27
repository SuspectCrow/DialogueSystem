// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"


#include "SCFLInteractionManager.generated.h"

class ASCBaseCharacter;

UCLASS()
class CROWFRAMEWORK_API USCFLInteractionManager : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	static void LaunchSimpleLineTrace(FHitResult& HitResult, UWorld* World, TArray<AActor*> IgnoredActors, FVector TraceStart, FVector TraceEnd, ECollisionChannel Channel = ECC_Visibility);
	static void LaunchInteractionLineTrace(FHitResult& HitResult, const ASCBaseCharacter* Character, ECollisionChannel Channel, float TraceLenght = 100.f, bool ShowDebug = true);
protected:
	static void DrawInteractionLine(UWorld* InWorld, FHitResult HitResult, bool PrintObjectNameOnScreen);

private:

public:

	
};
