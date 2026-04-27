#pragma once

#include "CoreMinimal.h"
#include "Engine/Texture2D.h"
#include "SCPlayerGameSettings.generated.h"

USTRUCT(BlueprintType)
struct CROWFRAMEWORK_API FSCPlayerGameSettings
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TMap<FName, float> FloatSettings;

	UPROPERTY()
	TMap<FName, bool> BoolSettings;
	
	UPROPERTY()
	TMap<FName, FString> StringSettings;
	
	UPROPERTY()
	TMap<FName, int> IntSettings;
};
