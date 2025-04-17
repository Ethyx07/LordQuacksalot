// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GhostEnemy.h"
#include "GhostEnemyController.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AGhostEnemyController : public AAIController
{
	GENERATED_BODY()
	
public:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	void SetNextPatrolPoint();

	UPROPERTY(EditDefaultsOnly, Category = Blackboard)
	UBlackboardData* AIBlackboard;
	
	UPROPERTY(EditDefaultsOnly, Category = Blackboard)
	UBehaviorTree* BehaviorTree;
	
	UPROPERTY(EditDefaultsOnly, Category = Blackboard)
	UBlackboardComponent* BlackboardComponent;

	AGhostEnemy* Controlled;

	int PatrolIndex = 0;
	
	
};
