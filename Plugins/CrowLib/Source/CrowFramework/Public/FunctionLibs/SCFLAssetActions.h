#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"


#include "SCFLAssetActions.generated.h"

UCLASS(BlueprintType)
class CROWFRAMEWORK_API USCFLAssetActions : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	static UObject* SCLoadAsset(const FString& FilePath, const TSubclassOf<UObject> AssetClass);
	
};
