// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "Quackpocalypse/Projectiles/BulletProjectile.h"
#include "CowboyDuck.h"
#include "PaperFlipbookComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "CowboyDuckController.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ACowboyDuckController : public AAIController
{
	GENERATED_BODY()

public:
	ACowboyDuckController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void ShootAtTarget();
	void Flee();
	void ResetAnimation();
	void Dying();

	UPROPERTY(EditDefaultsOnly, Category = Blackboard)
	UBlackboardData* AIBlackboard;
	
	UPROPERTY(EditDefaultsOnly, Category = Blackboard)
	UBehaviorTree* BehaviorTree;
	
	UPROPERTY(EditDefaultsOnly, Category = Blackboard)
	UBlackboardComponent* BlackboardComponent;

	UPROPERTY(EditAnywhere, Category = "Projectile")
	TSubclassOf<ABulletProjectile> BulletClass;
	
	UPROPERTY(EditAnywhere, Category = "Animation")
	UPaperFlipbook* ShootFlipbook;
	
	UPROPERTY(EditAnywhere, Category = "Animation")
	UPaperFlipbook* FlyFlipbook;

	UPROPERTY(EditAnywhere, Category = "Animation")
	UPaperFlipbook* IdleFlipbook;
	
	UPROPERTY(EditAnywhere, Category = "Animation")
	UPaperFlipbook* WalkFlipbook;
	
	UPROPERTY(EditAnywhere)
	float ShootCooldown = 2.0f;

	UPROPERTY(EditAnywhere)
	FVector FleeLocation;
	
	FTimerHandle ShootTimer;
	FTimerHandle AnimationTimer;
	UNavigationSystemV1* NavigationSystem;
	APaperPlayer* TargetPlayer;

	ACowboyDuck* Controlled;

	//Not added to UML
	float UpdateTargetLocation = 0;
	bool CheckIfTargetInLineOfSight();
	void TripleShotAtTarget();
	bool bCameraPosSet = false;

	
};
