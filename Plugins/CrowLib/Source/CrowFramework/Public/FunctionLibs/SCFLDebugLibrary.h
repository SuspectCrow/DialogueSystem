// Copyright (c) 2025 SuspectCrow. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"


#include "SCFLDebugLibrary.generated.h"

UENUM(BlueprintType)
enum class ESCLogType : uint8 
{
	SCLog_Default UMETA(DisplayName = "Default"),
	SCLog_Error UMETA(DisplayName = "Error"),
	SCLog_Success UMETA(DisplayName = "Success"),
	SCLog_Warning UMETA(DisplayName = "Warning"),

	SCLog_Max UMETA(Hidden)
};

UCLASS(BlueprintType)
class CROWFRAMEWORK_API USCFLDebugLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	// UFUNCTION(BlueprintCallable, meta=(DefaultToSelf="ContextObject", AutoCreateRefTerm="Color"))
	// static void SC_ALOG(UObject* ContextObject, const FString& Log, bool bPrintToScreen = true, FLinearColor Color = FLinearColor::Red, float TimeToDisplay = 5.f);

	UFUNCTION(BlueprintCallable, meta=(DefaultToSelf="ContextObject"))
	static void fSC_LOG(UObject* ContextObject, const FString& Log, bool bPrintToScreen = true, ESCLogType SCLogType = ESCLogType::SCLog_Default);

	
	
protected:
	
	
private:
	static FString TransformTextToLog(const FString& Text);
	static FString TransformTextToLog(const FString& Text, TSubclassOf<UObject> ObjectClass);
	static FString GetLogFilePath();
	
};

#define SC_LOG(Context, Message, ...) USCFLDebugLibrary::fSC_LOG(Context, Message, ##__VA_ARGS__)
