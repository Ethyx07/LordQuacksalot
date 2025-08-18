// Fill out your copyright notice in the Description page of Project Settings.


#include "UpdatePatrolLocation.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "Quackpocalypse/Enemy/GhostEnemyController.h"
/**
 * A service for the enemy ai that updates its patrol point to the next one (Allows for key patrol points that the enemy moves to in order)
 */


UUpdatePatrolLocation::UUpdatePatrolLocation()
{
	NodeName = "Update Patrol Location";
	Interval = 1.0f;
}

void UUpdatePatrolLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	AGhostEnemyController* GhostController = Cast<AGhostEnemyController>(OwnerComp.GetAIOwner());
	if(GhostController && GhostController->Controlled->PatrolPath.Num() > 0)
	{
		UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();
		FVector CurrentLocation = GhostController->GetPawn()->GetActorLocation();
		FVector TargetLocation = BlackboardComponent->GetValueAsVector("PatrolPoint");

		float Distance = FVector::Dist(CurrentLocation, TargetLocation);
		if(Distance <= 50.0f)
		{
			GhostController->SetNextPatrolPoint();
		}
	}
}
