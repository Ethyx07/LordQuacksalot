// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostEnemyController.h"

#include "BehaviorTree/BlackboardComponent.h"

void AGhostEnemyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if(!AIBlackboard)
	{
		return;
	}
	if(!ensure(BehaviorTree))
	{
		return;
	}
	UseBlackboard(AIBlackboard, BlackboardComponent);
	RunBehaviorTree(BehaviorTree);
	Controlled = Cast<AGhostEnemy>(InPawn);
	SetNextPatrolPoint();
}

void AGhostEnemyController::BeginPlay()
{
	Super::BeginPlay();
	
}

void AGhostEnemyController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AGhostEnemyController::SetNextPatrolPoint()
{
	PatrolIndex += 1;
	if(PatrolIndex > Controlled->PatrolPath.Num() - 1)
	{
		PatrolIndex = 0;
	}
	FVector PatrolPoint = Controlled->PatrolPath[PatrolIndex];
	BlackboardComponent->SetValueAsVector("PatrolPoint", PatrolPoint);
}
