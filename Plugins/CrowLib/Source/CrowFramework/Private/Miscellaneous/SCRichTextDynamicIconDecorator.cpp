// Copyright (c) 2025 SuspectCrow. All rights reserved.

#include "Miscellaneous/SCRichTextDynamicIconDecorator.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Brushes/SlateImageBrush.h"
#include "Slate/DeferredCleanupSlateBrush.h"

USCRichTextDynamicIconDecorator::USCRichTextDynamicIconDecorator(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

TSharedPtr<ITextDecorator> USCRichTextDynamicIconDecorator::CreateDecorator(URichTextBlock* InOwner)
{
	return MakeShareable(new FSCFRichTextDynamicIconDecorator(InOwner, this));
}

void USCRichTextDynamicIconDecorator::BuildCache()
{
	if (!ItemDataClass || bIsCacheBuilt)
	{
		return;
	}

	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	
	TArray<FAssetData> AssetList;
	FTopLevelAssetPath ClassPath = ItemDataClass->GetClassPathName();
	
	AssetRegistryModule.Get().GetAssetsByClass(ClassPath, AssetList, true);

	for (const FAssetData& AssetData : AssetList)
	{
		UObject* LoadedAsset = AssetData.GetAsset();
		
		if (LoadedAsset)
		{
			FProperty* NameProp = LoadedAsset->GetClass()->FindPropertyByName(TEXT("Name"));
			FObjectProperty* IconProp = CastField<FObjectProperty>(LoadedAsset->GetClass()->FindPropertyByName(TEXT("Icon")));

			if (NameProp && IconProp)
			{
				FName FoundName;
				NameProp->GetValue_InContainer(LoadedAsset, &FoundName);
				
				UObject* IconObj = IconProp->GetObjectPropertyValue_InContainer(LoadedAsset);
				UTexture2D* FoundIcon = Cast<UTexture2D>(IconObj);

				if (!FoundName.IsNone() && FoundIcon)
				{
					TextureCache.Add(FoundName, FoundIcon);
				}
			}
		}
	}

	bIsCacheBuilt = true;
}

const FSlateBrush* USCRichTextDynamicIconDecorator::FindBrushForName(FName InName)
{
	if (!bIsCacheBuilt)
	{
		BuildCache();
	}

	if (TSharedPtr<FDeferredCleanupSlateBrush>* CachedBrush = BrushCache.Find(InName))
	{
		return (*CachedBrush)->GetSlateBrush();
	}

	if (UTexture2D** FoundTexture = TextureCache.Find(InName))
	{
		if (*FoundTexture)
		{
			TSharedPtr<FDeferredCleanupSlateBrush> NewBrush = FDeferredCleanupSlateBrush::CreateBrush(*FoundTexture, IconSize);
			
			BrushCache.Add(InName, NewBrush);
			return NewBrush->GetSlateBrush();
		}
	}

	return nullptr;
}