// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuckController.h"

#include "BulletProjectile.h"
#include "CowboyDuck.h"

ACowboyDuckController::ACowboyDuckController()
{
}

void ACowboyDuckController::BeginPlay()
{
	Super::BeginPlay();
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

void ACowboyDuckController::ShootAtTarget()
{
	BlackboardComponent->ClearValue("bCanShoot");
	Controlled->EnemyFlipbook->SetFlipbook(ShootFlipbook);
	GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &ACowboyDuckController::ResetAnimation, Controlled->EnemyFlipbook->GetFlipbookLength(), false);
	FVector TargetDirection = TargetPlayer->GetActorLocation() -  GetPawn()->GetActorLocation();
	FVector SpawnLocation = GetPawn()->GetActorLocation();
	FRotator SpawnRotation = FRotator(0,0,0);
	TargetDirection.Normalize();
	ABulletProjectile* TempBullet = Cast<ABulletProjectile>(GetWorld()->SpawnActor(BulletClass, &SpawnLocation, &SpawnRotation));
	TempBullet->MovementDirection = TargetDirection;
	TempBullet->OwningActor = this;
	GetWorld()->GetTimerManager().SetTimer(ShootTimer, this, &ACowboyDuckController::ResetShoot, ShootCooldown, false);
}

void ACowboyDuckController::ResetShoot()
{
	BlackboardComponent->SetValueAsBool("bCanShoot", true);
}

void ACowboyDuckController::ResetAnimation()
{
	Controlled->EnemyFlipbook->SetFlipbook(IdleFlipbook);
}
