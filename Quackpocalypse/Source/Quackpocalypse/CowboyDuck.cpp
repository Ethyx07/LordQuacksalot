// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuck.h"

#include "CowboyDuckController.h"
#include "WesternPlayer.h"
#include "WestLogicManager.h"
#include "WorldInstance.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACowboyDuck::ACowboyDuck()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	EnemyFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	EnemyFlipbook->SetupAttachment(RootComponent);
	
}

// Called when the game starts or when spawned
void ACowboyDuck::BeginPlay()
{
	Super::BeginPlay();
	Cast<ACowboyDuckController>(GetController())->Controlled = this;
}

// Called every frame
void ACowboyDuck::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACowboyDuck::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACowboyDuck::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	//IDamageable::DealDamage_Implementation(HitActor, FiredActor);
	AWesternPlayer* Player = Cast<AWesternPlayer>(FiredActor);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	AWestLogicManager* LogicManager = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());
	if(Player)
	{
		Player->CurrentKills += 1;
		LogicManager->CheckWinCondition();
	}
	EnemyFlipbook->SetFlipbook(DieFlipbook);
	GetWorld()->GetTimerManager().SetTimer(ActionTimer, this, &ACowboyDuck::EnemyDespawn, EnemyFlipbook->GetFlipbookLength(), false);
	
	
	
}

void ACowboyDuck::EnemyDespawn()
{
	Spawner->ResetSpawner();
	this->Destroy();
}

void ACowboyDuck::SetNavigationRegion(UNavigationSystemV1* NavigationSystem)
{
	//Cast<ACowboyDuckController>(GetController())->NavigationSystem = Cast<UNavigationSystemV1>(NavigationSystem);
}

void ACowboyDuck::UpdateFlipbook(UPaperFlipbook* Flipbook)
{
	EnemyFlipbook->SetFlipbook(Flipbook);
}

