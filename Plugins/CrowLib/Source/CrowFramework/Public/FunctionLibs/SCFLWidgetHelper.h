#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SCFLWidgetHelper.generated.h"


class ASCBaseController;
class UWidget;
class ASCBaseCharacter;
class ASCBaseController;

UCLASS(Blueprintable, BlueprintType)
class CROWFRAMEWORK_API USCFLWidgetHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(DefaultToSelf="Target"))
	static ASCBaseCharacter* GetOwningCharacter(UWidget* Target);

	UFUNCTION(BlueprintCallable, BlueprintPure, meta=(DefaultToSelf="Target"))
	static ASCBaseController* GetOwningController(UWidget* Target);
	
};
