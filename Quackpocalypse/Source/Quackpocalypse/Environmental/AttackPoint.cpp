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
	EyeComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Eye"));
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));
	
	FlipbookComponent->SetupAttachment(RootComponent);
	EyeComponent->SetupAttachment(FlipbookComponent);
	BoxCollision->SetupAttachment(FlipbookComponent);

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AAttackPoint::OnComponentOverlap);

}

// Called when the game starts or when spawned
void AAttackPoint::BeginPlay()
{
	Super::BeginPlay();
	if(MaterialInterface) //Creates material instance for each tentacle
	{
		BackgroundMaterial = UMaterialInstanceDynamic::Create(MaterialInterface, 0); //Sets background panning material to the flipbook
		if(BackgroundMaterial)
		{
			FlipbookComponent->SetMaterial(0,BackgroundMaterial);
		}
	}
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
				EyeComponent->SetFlipbook(FlipbookMap["Attack"]);
				TempPlayer->DealDamage_Implementation(TempPlayer, this);
				TempPlayer->PlayerCaught();	//Calls player caught function which runs the return to checkpoint logic
				TempPlayer->bDamageable = false;
				GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &AAttackPoint::ResetAttack, EyeComponent->GetFlipbookLength() - 0.1, false);
			}
		}
	}
}

void AAttackPoint::CheckOverlap()
{
}

void AAttackPoint::StartAttack()
{
	EyeComponent->SetFlipbook(FlipbookMap["Warning"]); //Sets flipbook to warning. Gives player opportunity to dodge the attack
	GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &AAttackPoint::Attack, EyeComponent->GetFlipbookLength() - 0.1, false);
}

void AAttackPoint::Attack()
{
	if(BackgroundMaterial) //Sets panning speed to 0 as the eye has stopped at that location
	{
		BackgroundMaterial->SetScalarParameterValue("PanSpeed", 0);
	}
	EyeComponent->SetFlipbook(FlipbookMap["Attack"]); //Sets eye to open animation
	TArray<AActor*> HitActors;
	BoxCollision->GetOverlappingActors(HitActors, ABossPlayer::StaticClass()); //Checks if player is currently overlapping it and if so they are caught
	if(HitActors.Num() > 0)
	{
		Cast<ABossPlayer>(HitActors[0])->PlayerCaught();
		Cast<ABossPlayer>(HitActors[0])->DealDamage_Implementation(Cast<ABossPlayer>(HitActors[0]), this);
		Cast<ABossPlayer>(HitActors[0])->bDamageable = false;
	}
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &AAttackPoint::ResetAttack, EyeComponent->GetFlipbookLength() - 0.1, false);
}

void AAttackPoint::ResetAttack()
{
	if(BackgroundMaterial)
	{
		BackgroundMaterial->SetScalarParameterValue("PanSpeed", 1);
	}
	EyeComponent->SetFlipbook(FlipbookMap["Reset"]); //Returns attack point to default flipbook
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &AAttackPoint::ClearFlipbook, EyeComponent->GetFlipbookLength() - 0.1, false); //Found that subtracting 0.1 from the time prevents the flipbook from starting again
}

void AAttackPoint::ClearFlipbook()
{
	EyeComponent->SetFlipbook(FlipbookMap["Clear"]);
}
