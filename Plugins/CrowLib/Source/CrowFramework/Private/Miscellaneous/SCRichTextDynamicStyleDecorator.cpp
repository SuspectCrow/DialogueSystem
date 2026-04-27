// Copyright (c) 2025 SuspectCrow. All rights reserved.

#include "Miscellaneous/SCRichTextDynamicStyleDecorator.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Widgets/Text/STextBlock.h"

USCRichTextDynamicStyleDecorator::USCRichTextDynamicStyleDecorator(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StyleDataClass = USCIdentifiableTextStyle::StaticClass();
}

TSharedPtr<ITextDecorator> USCRichTextDynamicStyleDecorator::CreateDecorator(URichTextBlock* InOwner)
{
	return MakeShareable(new FSCFRichTextDynamicStyleDecorator(InOwner, this));
}

void USCRichTextDynamicStyleDecorator::BuildCache()
{
    UE_LOG(LogCrowStyle, Warning, TEXT("[CrowLog] BuildCache started (Blueprint Mode)."));

    if (bIsCacheBuilt) return;

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetList;
	
    FTopLevelAssetPath BlueprintClassPath(TEXT("/Script/Engine"), TEXT("Blueprint"));
    AssetRegistryModule.Get().GetAssetsByClass(BlueprintClassPath, AssetList, true);
	
    FString MyClassPath = USCIdentifiableTextStyle::StaticClass()->GetClassPathName().ToString();
    FString MyClassName = USCIdentifiableTextStyle::StaticClass()->GetName();

    UE_LOG(LogCrowStyle, Log, TEXT("[CrowLog] Scanned Blueprint Count: %d. Parent Class Searched: %s"), AssetList.Num(), *MyClassName);

    for (const FAssetData& AssetData : AssetList)
    {
        const FString ParentClassPath = AssetData.GetTagValueRef<FString>(TEXT("ParentClass"));
    	
        if (ParentClassPath.Contains(MyClassName))
        {
            UBlueprint* LoadedBlueprint = Cast<UBlueprint>(AssetData.GetAsset());
            
            if (LoadedBlueprint && LoadedBlueprint->GeneratedClass)
            {
                USCIdentifiableTextStyle* CDO = Cast<USCIdentifiableTextStyle>(LoadedBlueprint->GeneratedClass->GetDefaultObject());

                if (CDO)
                {
                    if (!CDO->StyleId.IsNone())
                    {
                        StyleCache.Add(CDO->StyleId, CDO);
                        UE_LOG(LogCrowStyle, Display, TEXT("[CrowLog] STYLE FOUND! -> ID: '%s' | File: %s"), *CDO->StyleId.ToString(), *AssetData.AssetName.ToString());
                    }
                    else
                    {
                        UE_LOG(LogCrowStyle, Error, TEXT("[CrowLog] WARNING: Style asset found but 'StyleId' is EMPTY! File: %s"), *AssetData.AssetName.ToString());
                    }
                }
            }
        }
    }
	
    bIsCacheBuilt = true;
    
    if(StyleCache.Num() == 0)
    {
        UE_LOG(LogCrowStyle, Error, TEXT("[CrowLog] CRITICAL: No styles loaded! Are you sure the files are derived from 'USCIdentifiableTextStyle'?"));
    }
    else
    {
        UE_LOG(LogCrowStyle, Warning, TEXT("[CrowLog] BuildCache Completed Successfully. Total: %d"), StyleCache.Num());
    }
}

const FTextBlockStyle* USCRichTextDynamicStyleDecorator::FindStyleForName(FName InName)
{
	if (!bIsCacheBuilt)
	{
		BuildCache();
	}
	
	if (TSharedPtr<FTextBlockStyle>* CachedStylePtr = InstancedStyleCache.Find(InName))
	{
		return CachedStylePtr->Get();
	}
	
	if (USCIdentifiableTextStyle** FoundAsset = StyleCache.Find(InName))
	{
		if (*FoundAsset)
		{
			UE_LOG(LogCrowStyle, Display, TEXT("[CrowLog] Style Found and Instantiating: %s"), *InName.ToString());
			
			TSharedPtr<FTextBlockStyle> NewStyle = MakeShared<FTextBlockStyle>();
			(*FoundAsset)->ToTextBlockStyle(*NewStyle);

			InstancedStyleCache.Add(InName, NewStyle);
			return NewStyle.Get();
		}
	}

	UE_LOG(LogCrowStyle, Error, TEXT("[CrowLog] ERROR: Style with ID '%s' not found! Check the cache list."), *InName.ToString());
	return nullptr;
}