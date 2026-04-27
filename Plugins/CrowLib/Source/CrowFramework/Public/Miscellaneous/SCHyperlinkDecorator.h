// Copyright (c) 2026 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/RichTextBlockDecorator.h"
#include "Styling/SlateTypes.h"
#include "SCHyperlinkDecorator.generated.h"

UCLASS(Blueprintable, BlueprintType)
class CROWFRAMEWORK_API USCHyperlinkDecorator : public URichTextBlockDecorator
{
	GENERATED_BODY()

public:
	USCHyperlinkDecorator(const FObjectInitializer& ObjectInitializer);

	virtual TSharedPtr<ITextDecorator> CreateDecorator(URichTextBlock* InOwner) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crow Style")
	FTextBlockStyle NormalTextStyle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crow Style")
	FTextBlockStyle HoverTextStyle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crow Style")
	FTextBlockStyle PressedTextStyle;
	
	FButtonStyle TransparentButtonStyle;
};