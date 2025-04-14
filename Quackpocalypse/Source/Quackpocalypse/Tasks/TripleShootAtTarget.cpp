// Fill out your copyright notice in the Description page of Project Settings.


#include "TripleShootAtTarget.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"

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
