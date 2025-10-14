// Fill out your copyright notice in the Description page of Project Settings.


#include "AttackPoint.h"

#include "Quackpocalypse/LogicManager/BossLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Quackpocalypse/Player/BossPlayer.h"

/*
 * The class used for the boss attacking in phase 2 of the fight (the search phase)
 */
// Sets default values
AAttackPoint::AAttackPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));

	FlipbookComponent->SetupAttachment(RootComponent);
	BoxCollision->SetupAttachment(FlipbookComponent);

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AAttackPoint::OnComponentOverlap);

}

// Called when the game starts or when spawned
void AAttackPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAttackPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAttackPoint::OnComponentOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor != this)
	{
		ABossPlayer* TempPlayer = Cast<ABossPlayer>(OtherActor); //Checks if player is the colliding actor
		if(TempPlayer)
		{
			if(!TempPlayer->bIsSneaking) //If player overlaps whilst not sneaking they are caught and attacked
			{
				TempPlayer->DealDamage_Implementation(TempPlayer, this);
				TempPlayer->PlayerCaught();	//Calls player caught function which runs the return to checkpoint logic
			}
		}
	}
}

void AAttackPoint::CheckOverlap()
{
}

void AAttackPoint::StartAttack()
{
	FlipbookComponent->SetFlipbook(FlipbookMap["Warning"]); //Sets flipbook to warning. Gives player opportunity to dodge the attack
	GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &AAttackPoint::Attack, 2.5, false);
}

void AAttackPoint::Attack()
{
	FlipbookComponent->SetFlipbook(FlipbookMap["Attack"]); //Sets flipbook to attack
	TArray<AActor*> HitActors;
	BoxCollision->GetOverlappingActors(HitActors, ABossPlayer::StaticClass()); //Checks if player is currently overlapping it and if so they are caught
	if(HitActors.Num() > 0)
	{
		Cast<ABossPlayer>(HitActors[0])->PlayerCaught();
	}
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &AAttackPoint::ResetAttack, 1.5f, false);
}

void AAttackPoint::ResetAttack()
{
	FlipbookComponent->SetFlipbook(FlipbookMap["Default"]); //Returns attack point to default flipbook
}
