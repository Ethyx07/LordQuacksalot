// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuckController.h"

#include "Quackpocalypse/Projectiles/BulletProjectile.h"
#include "CowboyDuck.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/WestLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Quackpocalypse/Player/WesternPlayer.h"

/**
 * Controller for all cowboy ducks. Used for Billy Jr, normal ducks and Sheriff Boss
 */

ACowboyDuckController::ACowboyDuckController()
{
}

void ACowboyDuckController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	TargetPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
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
	if(TargetPlayer)
	{
		Controlled->EnemyFlipbook->SetRelativeRotation(TargetPlayer->FlipbookComponent->GetComponentRotation()); //Ensures enemy always faces player
	}
	UpdateTargetLocation += DeltaSeconds;
	if(FVector::Dist(TargetPlayer->GetActorLocation(), Controlled->GetActorLocation()) >= 700.0f)
	{
		BlackboardComponent->SetValueAsBool("bTripleShot", true);
	}
	else
	{
		BlackboardComponent->ClearValue("bTripleShot");
	}
	if(TargetPlayer && UpdateTargetLocation >= 1.5) //Sets target position every 1.5s
	{
		UpdateTargetLocation = 0;
		BlackboardComponent->SetValueAsVector("PlayerPosition", TargetPlayer->GetActorLocation());
	}
	if(!BlackboardComponent->GetValueAsBool("bDying"))
	{
		if(Controlled->GetVelocity().X != 0 || Controlled->GetVelocity().Y != 0)
		{
			Controlled->EnemyFlipbook->SetFlipbook(WalkFlipbook);
		}
			
	}
	
}

void ACowboyDuckController::ShootAtTarget()
{
	if(CheckIfTargetInLineOfSight()) //Calls a function that checks if the player is in direct LOS instead of just shooting through walls
	{
		Controlled->EnemyFlipbook->SetFlipbook(ShootFlipbook);
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &ACowboyDuckController::ResetAnimation, Controlled->EnemyFlipbook->GetFlipbookLength(), false);
		FVector TargetDirection = TargetPlayer->GetActorLocation() -  GetPawn()->GetActorLocation();
		FVector SpawnLocation = GetPawn()->GetActorLocation();
		FRotator SpawnRotation = GetPawn()->GetActorRotation();
		TargetDirection.Normalize();
		ABulletProjectile* TempBullet = Cast<ABulletProjectile>(GetWorld()->SpawnActor(BulletClass, &SpawnLocation, &SpawnRotation));
		TempBullet->MovementDirection = TargetDirection;
		TempBullet->OwningActor = this;
		TempBullet->FlipbookComponent->SetRelativeRotation(Controlled->EnemyFlipbook->GetRelativeRotation());
	}
	
}

void ACowboyDuckController::Dying() //When dying, cancels ability to do anything except for stand still and play die animation
{
	BlackboardComponent->SetValueAsBool("bDying", true);
	BlackboardComponent->ClearValue("bCanShoot");
}

bool ACowboyDuckController::CheckIfTargetInLineOfSight() //Fires a ray from enemy sight to player. If it hits player then it means it has direct LOS and returns true
{
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(Controlled);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
	  HitResult,
	  Controlled->GetActorLocation(),
	  TargetPlayer->GetActorLocation(),
	  ECC_Pawn, // Use visibility channel for hits
	  QueryParams
  );
	
	//DrawDebugLine(GetWorld(), Controlled->GetActorLocation(), TargetPlayer->GetActorLocation(), FColor::Red, false, 2.0, 0, 2.0);
	if(bHit)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s"), *HitResult.GetActor()->GetName()) 
		if(HitResult.GetActor() == TargetPlayer)
		{
			return true;	
		}
	}
	return false;
}

void ACowboyDuckController::TripleShotAtTarget() //Tri shot that fires 3 bullets in a spray style
{
	if(CheckIfTargetInLineOfSight())
	{
		Controlled->EnemyFlipbook->SetFlipbook(ShootFlipbook);
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &ACowboyDuckController::ResetAnimation, Controlled->EnemyFlipbook->GetFlipbookLength(), false);
		for(int i = 0; i < 3; i++)
		{
			FVector TargetDirection = TargetPlayer->GetActorLocation() -  GetPawn()->GetActorLocation();
			FVector SpawnLocation = GetPawn()->GetActorLocation();
			FRotator SpawnRotation = GetPawn()->GetActorRotation() + FRotator(0,90, 0);
			TargetDirection.Normalize();
			int RotationAngle = -15 + (15 * i); //First shot is -15 degrees rotation of enemy forward vector, then 0 degrees then +15 degrees making a spray pattern
			FRotator BulletRotation = FRotator(0,RotationAngle,0);
			TargetDirection = BulletRotation.RotateVector(TargetDirection);
			ABulletProjectile* TempBullet = Cast<ABulletProjectile>(GetWorld()->SpawnActor(BulletClass, &SpawnLocation, &SpawnRotation));
			TempBullet->MovementDirection = TargetDirection;
			TempBullet->OwningActor = this;
		}
		
	}
	
}

void ACowboyDuckController::Flee() //Plays when target goal for the area is complete, the survivors fly away and despawn
{
	Controlled->EnemyFlipbook->SetFlipbook(FlyFlipbook);
	BlackboardComponent->ClearValue("bCanShoot");
	BlackboardComponent->SetValueAsBool("bFleeing", true);
	BlackboardComponent->SetValueAsVector("MoveToPosition", FleeLocation);
}



void ACowboyDuckController::ResetAnimation() //If they arent moving or dying they play their idle animation
{
	if(!BlackboardComponent->GetValueAsBool("bDying") || !BlackboardComponent->GetValueAsBool("bFleeing"))
	{
		Controlled->EnemyFlipbook->SetFlipbook(IdleFlipbook);
	}
}


