// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "Miscellaneous/SCHyperlinkDecorator.h"

#include "Widgets/Text/STextBlock.h"
#include "GenericPlatform/GenericPlatformProcess.h"

class FSCHyperlinkDecorator : public FRichTextDecorator
{
public:
	FSCHyperlinkDecorator(URichTextBlock* InOwner, USCHyperlinkDecorator* InDecorator)
		: FRichTextDecorator(InOwner), Decorator(InDecorator)
	{
	}

	virtual bool Supports(const FTextRunParseResults& RunParseResult, const FString& Text) const override
	{
		return RunParseResult.Name.Equals(TEXT("a"), ESearchCase::IgnoreCase) 
			&& RunParseResult.MetaData.Contains(TEXT("url"));
	}

protected:
	virtual TSharedPtr<SWidget> CreateDecoratorWidget(const FTextRunInfo& TextInfo, const FTextBlockStyle& DefaultTextStyle) const override
	{
		FString TargetUrl = TextInfo.MetaData[TEXT("url")];
		FString LinkContent = TextInfo.MetaData.Contains(TEXT("content")) ? TextInfo.MetaData[TEXT("content")] : TEXT("Link");

		if (!TargetUrl.StartsWith("http"))
		{
			TargetUrl = "https://" + TargetUrl;
		}
		
		TSharedPtr<SButton> LinkButton;
		
		SAssignNew(LinkButton, SButton)
			.ButtonStyle(&Decorator->TransparentButtonStyle)
			.Cursor(EMouseCursor::Hand)
			.ContentPadding(FMargin(0))
			.OnClicked(FOnClicked::CreateLambda([TargetUrl]() -> FReply
			{
				FPlatformProcess::LaunchURL(*TargetUrl, nullptr, nullptr);
				return FReply::Handled();
			}));
		
		TWeakPtr<SButton> WeakLinkBtn = LinkButton;
		
		LinkButton->SetContent(
			SNew(STextBlock)
			.Text(FText::FromString(LinkContent))
			.Font(Decorator->NormalTextStyle.Font)
			.ColorAndOpacity_Lambda([WeakLinkBtn, this]() -> FSlateColor
			{
				if (TSharedPtr<SButton> SafeBtn = WeakLinkBtn.Pin())
				{
					if (SafeBtn->IsPressed())
					{
						return Decorator->PressedTextStyle.ColorAndOpacity;
					}
					else if (SafeBtn->IsHovered())
					{
						return Decorator->HoverTextStyle.ColorAndOpacity;
					}
				}
				return Decorator->NormalTextStyle.ColorAndOpacity;
			})
		);

		return LinkButton;
	}

private:
	USCHyperlinkDecorator* Decorator;
};

USCHyperlinkDecorator::USCHyperlinkDecorator(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	NormalTextStyle.SetColorAndOpacity(FLinearColor::Blue);
	NormalTextStyle.SetFont(FCoreStyle::GetDefaultFontStyle("Regular", 12));

	HoverTextStyle = NormalTextStyle;
	HoverTextStyle.SetColorAndOpacity(FLinearColor::Red);

	PressedTextStyle = NormalTextStyle;
	PressedTextStyle.SetColorAndOpacity(FLinearColor::Green);

	TransparentButtonStyle.SetNormal(FSlateNoResource());
	TransparentButtonStyle.SetHovered(FSlateNoResource());
	TransparentButtonStyle.SetPressed(FSlateNoResource());
	TransparentButtonStyle.SetDisabled(FSlateNoResource());
	TransparentButtonStyle.SetNormalPadding(FMargin(0));
	TransparentButtonStyle.SetPressedPadding(FMargin(0));
}

TSharedPtr<ITextDecorator> USCHyperlinkDecorator::CreateDecorator(URichTextBlock* InOwner)
{
	return MakeShareable(new FSCHyperlinkDecorator(InOwner, this));
}