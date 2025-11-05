// Fill out your copyright notice in the Description page of Project Settings.


#include "PlatformActor.h"

#include "Quackpocalypse/Player/BossPlayer.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

// Sets default values
APlatformActor::APlatformActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlatformComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Mesh"));
	OverlapBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Overlap Box"));

	PlatformComponent->SetupAttachment(RootComponent);
	OverlapBox->SetupAttachment(PlatformComponent);

	OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &APlatformActor::OnOverlapEnter); //Sets up overlap for when player steps onto platform
	OverlapBox->OnComponentEndOverlap.AddDynamic(this, &APlatformActor::OnOverlapExit); //Updates platform state when player leaves the platform
}

// Called when the game starts or when spawned
void APlatformActor::BeginPlay()
{
	Super::BeginPlay();
	if(MaterialInterface)
	{
		PlatformMaterial = UMaterialInstanceDynamic::Create(MaterialInterface, 0);
		if(PlatformMaterial) //Sets custom dynamic material. Will have its value dynamically changed when targeted for attack
		{
			PlatformComponent->SetMaterial( 0, PlatformMaterial);
			PlatformMaterial->SetScalarParameterValue("LerpOpacity", 0);
		}
	}
}

// Called every frame
void APlatformActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(bAttackActive && PlatformMaterial) //Starts changing colour if this platform is targeted for attack
	{
		if(OpacityValue < 0.8)
		{
			OpacityValue += (DeltaTime/AttackSpeed);
			PlatformMaterial->SetScalarParameterValue("LerpOpacity", OpacityValue);
		}
		else
		{
			
			bAttackActive = false;
			OpacityValue = 0;
			PlatformMaterial->SetScalarParameterValue("LerpOpacity", OpacityValue);
		}
	}
	
}

void APlatformActor::BeginAttack()
{
	bAttackActive = true;
}

void APlatformActor::DealDamage()
{
	Play(TentacleEvent);
	TArray<AActor*> HitActors;
	OverlapBox->GetOverlappingActors(HitActors, ABossPlayer::StaticClass()); //Checks if player is still overlapping it and stores those actors
	if(HitActors.Num() > 0)
	{
		ABossPlayer* TempPlayer = Cast<ABossPlayer>(HitActors[0]); //Only takes the one at index 0 as that should be the only player (changed in future if coop was added)
		TempPlayer->DealDamage_Implementation(TempPlayer, this);
	}
}

void APlatformActor::OnOverlapEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) //On player entering the platforms area it sets its bool to true so boss knows which platform to target
{
	if(Cast<APaperPlayer>(OtherActor))
	{
		bHasPlayer = true;
	}
}

void APlatformActor::OnOverlapExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) //On player leaving the area boss will no longer target that platform
{
	if(Cast<APaperPlayer>(OtherActor))
	{
		bHasPlayer = false;
	}
}




