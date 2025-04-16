// Fill out your copyright notice in the Description page of Project Settings.


#include "UpdatePatrolLocation.h"

#include "Quackpocalypse/Enemy/GhostEnemyController.h"

UUpdatePatrolLocation::UUpdatePatrolLocation()
{
	NodeName = "Update Patrol Location";
	Interval = 1.0f;
}

void UUpdatePatrolLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	AGhostEnemyController* GhostController = Cast<AGhostEnemyController>(OwnerComp.GetAIOwner());
}
