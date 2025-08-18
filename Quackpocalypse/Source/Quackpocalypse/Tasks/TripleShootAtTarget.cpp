// Fill out your copyright notice in the Description page of Project Settings.


#include "TripleShootAtTarget.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"
/**
 * Custom task for shooting a spreadshot 3 bullet attack at the player when they are confirmed to be in LOS. Used by boss enemies
 */

EBTNodeResult::Type UTripleShootAtTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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
    	MyController->TripleShotAtTarget();
    
    	return EBTNodeResult::Succeeded;
}
