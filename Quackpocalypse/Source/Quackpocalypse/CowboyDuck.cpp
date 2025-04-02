// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuck.h"

#include "WesternPlayer.h"
#include "WestLogicManager.h"
#include "WorldInstance.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACowboyDuck::ACowboyDuck()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
}

// Called when the game starts or when spawned
void ACowboyDuck::BeginPlay()
{
	Super::BeginPlay();
	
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
	Spawner->ResetSpawner();
	this->Destroy();
}

