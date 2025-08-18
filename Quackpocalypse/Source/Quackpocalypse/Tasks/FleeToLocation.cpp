// Fill out your copyright notice in the Description page of Project Settings.


#include "FleeToLocation.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"
/**
 * Custom task that overrides the AI and forces it to flee to a location before destroying it. Used when there are more enemies than the number required to
 * be defeated and the remainder run away
 */

UFleeToLocation::UFleeToLocation()
{
	bNotifyTick = true;
}

EBTNodeResult::Type UFleeToLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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
	UBlackboardComponent* BlackboardComp = MyController->BlackboardComponent;
	if(!BlackboardComp)
	{
		return EBTNodeResult::Failed;
	}
	TargetLocation = MyController->FleeLocation;
	
	return EBTNodeResult::InProgress;
}

void UFleeToLocation::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	UBehaviorTreeComponent* Component = &OwnerComp;

	if(!Component)
	{
		return;
	}
	ACowboyDuckController* MyController = Cast<ACowboyDuckController>(Component->GetOwner());
	if(!MyController)
	{
		return;
	}
	APawn* AIPawn = MyController->GetPawn();
	if(!AIPawn)
	{
		return;
	}
	AIPawn->SetActorEnableCollision(false);
	FVector CurrentLocation = AIPawn->GetActorLocation();
	FVector Direction = (TargetLocation - CurrentLocation).GetSafeNormal();
	float Speed = 600.0f;

	FVector NewLocation = CurrentLocation + Direction * Speed * DeltaSeconds;
	AIPawn->SetActorLocation(NewLocation);
	
	if (FVector::Dist(CurrentLocation, TargetLocation) < 50.0f) // Stop when close enough
		{
			AIPawn->Destroy();
			FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		}
}
