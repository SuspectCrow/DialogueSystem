#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SCInteractionInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class USCInteractionInterface : public UInterface
{
	GENERATED_BODY()
};

class CROWFRAMEWORK_API ISCInteractionInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interaction")
	void Interact(AActor* Interactor, FName InteractionType);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void OnFocusStart();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void OnFocusEnd();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	float GetInteractionDistance();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interaction")
	bool CanInteractWithType(FName InteractionType);
};