//  Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "SCDialogueLine.h"

#include "SCDialogueTableRow.generated.h"

USTRUCT(BlueprintType)
struct FSCDialogueTableRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSCDialogueLine DialogueData;
};
