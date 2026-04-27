// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "FunctionLibs/SCFLAssetActions.h"

UObject* USCFLAssetActions::SCLoadAsset(const FString& FilePath, const TSubclassOf<UObject> AssetClass)
{
	FSoftObjectPath AssetRef(FilePath);
	return  StaticLoadObject(AssetClass, nullptr, *AssetRef.ToString());
}
