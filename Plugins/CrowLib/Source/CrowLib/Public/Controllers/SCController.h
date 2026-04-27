// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Controllers/SCBaseController.h"


#include "SCController.generated.h"

class USCBaseStorageComponent;

UCLASS()
class CROWLIB_API ASCController : public ASCBaseController
{
	GENERATED_BODY()
public:

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool IsCharacterMenuVisible() const;
	
protected:

	virtual void BeginPlay() override;
	
private:

public:
	
};
 