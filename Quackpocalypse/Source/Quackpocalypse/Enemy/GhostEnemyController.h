// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionComponent.h"
#include "GhostEnemy.h"
#include "Quackpocalypse/Player/StealthPlayer.h"
#include "GhostEnemyController.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AGhostEnemyController : public AAIController
{
	GENERATED_BODY()
	
public:

	AGhostEnemyController();
	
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

	AStealthPlayer* TargetPlayer;

	int PatrolIndex = 0;

	UFUNCTION()
	void OnSensesUpdated(AActor* UpdatedActor, FAIStimulus Stimulus);

	UPROPERTY(EditAnywhere)
	float SightRadius = 500;

	UPROPERTY(EditAnywhere)
	float SightAge = 3.5f;

	UPROPERTY(EditAnywhere)
	float LoseSightRadius = SightRadius + 50;

	UPROPERTY(EditAnywhere)
	float FieldOfView;
	
	UPROPERTY(EditAnywhere)
	UAISenseConfig_Sight* SightConfiguration;
	
	
};
