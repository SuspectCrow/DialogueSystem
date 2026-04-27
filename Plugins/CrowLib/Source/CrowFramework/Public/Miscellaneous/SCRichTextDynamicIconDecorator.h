// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/RichTextBlockDecorator.h"
#include "Engine/DataAsset.h"
#include "Styling/SlateBrush.h"
#include "SCRichTextDynamicIconDecorator.generated.h"

class FDeferredCleanupSlateBrush;


UCLASS(Blueprintable, BlueprintType)
class CROWFRAMEWORK_API USCRichTextDynamicIconDecorator : public URichTextBlockDecorator
{
	GENERATED_BODY()

public:
	USCRichTextDynamicIconDecorator(const FObjectInitializer& ObjectInitializer);

	virtual TSharedPtr<ITextDecorator> CreateDecorator(URichTextBlock* InOwner) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	TSubclassOf<UPrimaryDataAsset> ItemDataClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FVector2D IconSize = FVector2D(32.f, 32.f);
	
	const FSlateBrush* FindBrushForName(FName InName);

protected:
	UPROPERTY()
	TMap<FName, UTexture2D*> TextureCache;
	
	TMap<FName, TSharedPtr<FDeferredCleanupSlateBrush>> BrushCache;

	bool bIsCacheBuilt = false;

	void BuildCache();
};


class FSCFRichTextDynamicIconDecorator : public FRichTextDecorator
{
public:
	FSCFRichTextDynamicIconDecorator(URichTextBlock* InOwner, USCRichTextDynamicIconDecorator* InRenderer)
		: FRichTextDecorator(InOwner), Renderer(InRenderer)
	{
	}

	virtual bool Supports(const FTextRunParseResults& RunParseResult, const FString& Text) const override
	{
		return RunParseResult.Name == TEXT("item") && RunParseResult.MetaData.Contains(TEXT("id"));
	}

protected:
	
	virtual TSharedPtr<SWidget> CreateDecoratorWidget(const FTextRunInfo& TextInfo, const FTextBlockStyle& DefaultTextStyle) const override
	{
		const FString ItemIdString = TextInfo.MetaData[TEXT("id")];
		const FName ItemId = FName(*ItemIdString);
		
		const FSlateBrush* MyBrush = Renderer->FindBrushForName(ItemId);
		
		if (!MyBrush)
		{
			return TSharedPtr<SWidget>();
		}
		
		return SNew(SImage)
			.Image(MyBrush);
	}

private:
	USCRichTextDynamicIconDecorator* Renderer;
};