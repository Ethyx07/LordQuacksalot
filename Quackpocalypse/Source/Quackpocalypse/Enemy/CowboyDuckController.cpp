// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuckController.h"

#include "Quackpocalypse/Projectiles/BulletProjectile.h"
#include "CowboyDuck.h"

ACowboyDuckController::ACowboyDuckController()
{
}

void ACowboyDuckController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	TargetPlayer = GetWorld()->GetFirstPlayerController()->GetPawn();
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
}

void ACowboyDuckController::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACowboyDuckController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateTargetLocation += DeltaSeconds;
	if(TargetPlayer && UpdateTargetLocation >= 1.5)
	{
		UpdateTargetLocation = 0;
		BlackboardComponent->SetValueAsVector("PlayerPosition", TargetPlayer->GetActorLocation());
	}
}

void ACowboyDuckController::ShootAtTarget()
{
	Controlled->EnemyFlipbook->SetFlipbook(ShootFlipbook);
	GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &ACowboyDuckController::ResetAnimation, Controlled->EnemyFlipbook->GetFlipbookLength(), false);
	FVector TargetDirection = TargetPlayer->GetActorLocation() -  GetPawn()->GetActorLocation();
	FVector SpawnLocation = GetPawn()->GetActorLocation();
	FRotator SpawnRotation = FRotator(0,0,0);
	TargetDirection.Normalize();
	ABulletProjectile* TempBullet = Cast<ABulletProjectile>(GetWorld()->SpawnActor(BulletClass, &SpawnLocation, &SpawnRotation));
	TempBullet->MovementDirection = TargetDirection;
	TempBullet->OwningActor = this;
}

void ACowboyDuckController::Dying()
{
	BlackboardComponent->SetValueAsBool("bDying", true);
	BlackboardComponent->ClearValue("bCanShoot");
}

void ACowboyDuckController::Flee()
{
	Controlled->EnemyFlipbook->SetFlipbook(FlyFlipbook);
	BlackboardComponent->ClearValue("bCanShoot");
	BlackboardComponent->SetValueAsBool("bFleeing", true);
	BlackboardComponent->SetValueAsVector("MoveToPosition", FleeLocation);
}



void ACowboyDuckController::ResetAnimation()
{
	if(!BlackboardComponent->GetValueAsBool("bDying") || !BlackboardComponent->GetValueAsBool("bFleeing"))
	{
		Controlled->EnemyFlipbook->SetFlipbook(IdleFlipbook);
	}
}


