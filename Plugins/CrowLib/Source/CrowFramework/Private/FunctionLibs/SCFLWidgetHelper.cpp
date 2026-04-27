#include "FunctionLibs/SCFLWidgetHelper.h"

#include "Characters/SCBaseCharacter.h"
#include "Components/Widget.h"
#include "Controllers/SCBaseController.h"

ASCBaseCharacter* USCFLWidgetHelper::GetOwningCharacter(UWidget* Target)
{
	if (!Target || !Target->GetOwningPlayer() || !Target->GetOwningPlayer()->GetPawn() || !Target->GetOwningPlayer()->GetPawn()->IsA(ASCBaseCharacter::StaticClass())) return nullptr;
	return Cast<ASCBaseCharacter>(Target->GetOwningPlayer()->GetPawn()); 
}

ASCBaseController* USCFLWidgetHelper::GetOwningController(UWidget* Target)
{
	if (!Target || !Target->GetOwningPlayer() || !Target->GetOwningPlayer()->IsA(ASCBaseController::StaticClass())) return nullptr;
	return Cast<ASCBaseController>(Target->GetOwningPlayer());
}
