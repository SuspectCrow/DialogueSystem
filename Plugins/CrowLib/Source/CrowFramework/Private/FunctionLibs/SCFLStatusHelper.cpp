// Copyright (c) 2025 SuspectCrow. All rights reserved.


#include "FunctionLibs/SCFLStatusHelper.h"

#include "Components/SCBaseSimpleStatusComponent.h"

USCBaseSimpleStatusComponent* USCFLStatusHelper::GetStatusComponent(AActor* FromActor, FName StatusName)
{
	if (StatusName.IsNone() || !FromActor)
	{
		UE_LOG(LogTemp, Error, TEXT("[%hs:%d] There is no Storage Component named '%s'."), __FILE__, __LINE__, *StatusName.ToString());
		return nullptr;
	}
	
	TArray<UActorComponent*> StorageComponents;
	FromActor->GetComponents(USCBaseSimpleStatusComponent::StaticClass(), StorageComponents, true);
	if (StorageComponents.IsEmpty()) return nullptr;
	
	USCBaseSimpleStatusComponent* FoundedStatusComponent = nullptr;
	for (UActorComponent* SC : StorageComponents)
	{
		if (USCBaseSimpleStatusComponent* StorageComponent = Cast<USCBaseSimpleStatusComponent>(SC))
		{
			if (StorageComponent->GetStatusName() == StatusName)
			{
				FoundedStatusComponent = StorageComponent;
				break;
			}
		}
	}

	if (!FoundedStatusComponent && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, FString::Printf(TEXT("[%hs:%d] There is no Storage Component named '%s'."), __FILE__, __LINE__, *StatusName.ToString()));
	}

	return FoundedStatusComponent;
}
