// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "FunctionLibs/SCFLDebugLibrary.h"

void USCFLDebugLibrary::fSC_LOG(UObject* ContextObject, const FString& Log, bool bPrintToScreen, ESCLogType SCLogType)
{
	FString Red = TEXT("\x1B[31m");
	FString Reset = TEXT("\x1B[0m");
	FString ColoredLog = Red + Log + Reset;

	FFileHelper::SaveStringToFile(ColoredLog, *GetLogFilePath(), FFileHelper::EEncodingOptions::AutoDetect, &IFileManager::Get(), FILEWRITE_Append);

	if (bPrintToScreen && GEngine && ContextObject)
	{
		FColor LogColor = FColor::White;
		switch (SCLogType)
		{
		case ESCLogType::SCLog_Default:
			break;
		case ESCLogType::SCLog_Error:
			LogColor = FColor::Red;
			break;
		case ESCLogType::SCLog_Success:
			LogColor = FColor::Green;
			break;
		case ESCLogType::SCLog_Warning:
			LogColor = FColor::Orange;
			break;
		case ESCLogType::SCLog_Max:
			break;
		default:
			break;
		}
		
		GEngine->AddOnScreenDebugMessage(-1, 5.f, LogColor, Log);
	}
}

//! PRIVATE

FString USCFLDebugLibrary::TransformTextToLog(const FString& Text)
{
	return  FString::Printf(TEXT("[%s] | %s \n"), *FDateTime::Now().ToString(), *Text);
}

FString USCFLDebugLibrary::TransformTextToLog(const FString& Text, TSubclassOf<UObject> ObjectClass)
{
	return  FString::Printf(TEXT("[%s] %s | %s \n"), *FDateTime::Now().ToString(), *ObjectClass->GetName(), *Text);
}

FString USCFLDebugLibrary::GetLogFilePath()
{
	return FPaths::ProjectLogDir() + "SCDebugLogs.log";
}
