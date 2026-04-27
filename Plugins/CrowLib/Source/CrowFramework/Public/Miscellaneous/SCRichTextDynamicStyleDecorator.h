// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonTextBlock.h"
#include "Components/RichTextBlockDecorator.h"
#include "SCRichTextDynamicStyleDecorator.generated.h"

DEFINE_LOG_CATEGORY_STATIC(LogCrowStyle, Log, All);

UCLASS(Blueprintable, BlueprintType)
class CROWFRAMEWORK_API USCIdentifiableTextStyle : public UCommonTextStyle
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FName StyleId;
};

UCLASS(Blueprintable, BlueprintType)
class CROWFRAMEWORK_API USCRichTextDynamicStyleDecorator : public URichTextBlockDecorator
{
	GENERATED_BODY()

public:
	USCRichTextDynamicStyleDecorator(const FObjectInitializer& ObjectInitializer);

	virtual TSharedPtr<ITextDecorator> CreateDecorator(URichTextBlock* InOwner) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	TSubclassOf<USCIdentifiableTextStyle> StyleDataClass;
	
	const FTextBlockStyle* FindStyleForName(FName InName);

protected:
	UPROPERTY()
	TMap<FName, USCIdentifiableTextStyle*> StyleCache;
	
	TMap<FName, TSharedPtr<FTextBlockStyle>> InstancedStyleCache;

	bool bIsCacheBuilt = false;

	void BuildCache();
};

class FSCFRichTextDynamicStyleDecorator : public FRichTextDecorator
{
public:
	FSCFRichTextDynamicStyleDecorator(URichTextBlock* InOwner, USCRichTextDynamicStyleDecorator* InRenderer)
		: FRichTextDecorator(InOwner), Renderer(InRenderer)
	{
	}

	virtual bool Supports(const FTextRunParseResults& RunParseResult, const FString& Text) const override
	{
		if (RunParseResult.Name.Equals(TEXT("textstyle"), ESearchCase::IgnoreCase) 
		&& RunParseResult.MetaData.Contains(TEXT("id")))
		{
			return true;
		}
	
		return false;
	}

protected:
	virtual TSharedPtr<SWidget> CreateDecoratorWidget(const FTextRunInfo& TextInfo, const FTextBlockStyle& DefaultTextStyle) const override
	{
		const FString StyleIdString = TextInfo.MetaData[TEXT("id")];
		const FName StyleId = FName(*StyleIdString);

		UE_LOG(LogCrowStyle, Warning, TEXT("[CrowLog] CreateDecoratorWidget Triggered. Requested ID: %s"), *StyleIdString);

		FString ContentString = "NULL";
		if(TextInfo.MetaData.Contains(TEXT("content")))
		{
			ContentString = TextInfo.MetaData[TEXT("content")];
		}
	
		const FTextBlockStyle* FoundStyle = Renderer->FindStyleForName(StyleId);

		if (!FoundStyle)
		{
			UE_LOG(LogCrowStyle, Error, TEXT("[CrowLog] Failed to create widget, style MISSING: %s"), *StyleIdString);
			return TSharedPtr<SWidget>();
		}
		
		return SNew(SBox)
			.VAlign(VAlign_Center)
			.Padding(FMargin(0, -2, 0, 0))
			[
				SNew(STextBlock)
				.Text(FText::FromString(ContentString))
				.TextStyle(FoundStyle)
			];
	}

private:
	USCRichTextDynamicStyleDecorator* Renderer;
};