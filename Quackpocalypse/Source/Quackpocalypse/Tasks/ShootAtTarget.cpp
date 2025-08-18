// Fill out your copyright notice in the Description page of Project Settings.


#include "ShootAtTarget.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"

/**
 * Custom task for shooting at the player when its confirmed that they have LOS
 */

EBTNodeResult::Type UShootAtTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBehaviorTreeComponent* Component = &OwnerComp;

	if(!Component)
	{
		return EBTNodeResult::Failed;
	}
	ACowboyDuckController* MyController = Cast<ACowboyDuckController>(Component->GetOwner());
	if(!MyController)
	{
		return EBTNodeResult::Failed;
	}
	MyController->ShootAtTarget();

	return EBTNodeResult::Succeeded;
}
