// Fill out your copyright notice in the Description page of Project Settings.


#include "Spawner.h"

#include "NavigationSystem.h"

// Sets default values
ASpawner::ASpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ASpawner::BeginPlay()
{
	Super::BeginPlay();
	FVector SpawnLocation = GetActorLocation();
	SpawnFloor = FireRayDown(SpawnLocation, SpawnLocation - FVector(0,0,1000.0f));
}

// Called every frame
void ASpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


FVector ASpawner::FireRayDown(FVector StartLocation, FVector EndLocation)
{
	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	FNavLocation ProjectedLocation;
	if (NavSys && NavSys->ProjectPointToNavigation(StartLocation, ProjectedLocation, FVector(500, 500, 500)))
	{
		return ProjectedLocation.Location;
	}
	return FVector(0,0,0);
}

AActor* ASpawner::SpawnEnemy()
{
	if(SpawnedEnemy == nullptr)
	{
		FVector SpawnLocation = GetActorLocation();
		FRotator SpawnRotation = GetActorRotation();
		/*UE_LOG(LogTemp, Warning, TEXT("%f"), SpawnFloor.Z)
		if(!SpawnFloor.IsNearlyZero())
		{
			SpawnedEnemy = GetWorld()->SpawnActor(EnemyClass, &SpawnFloor, &SpawnRotation);
		}
		else
		{
			SpawnedEnemy = GetWorld()->SpawnActor(EnemyClass, &SpawnLocation, &SpawnRotation);

		}*/
		SpawnedEnemy = GetWorld()->SpawnActor(EnemyClass, &SpawnLocation, &SpawnRotation);
		return SpawnedEnemy;
	}
	return nullptr;
}

void ASpawner::ResetSpawner()
{
	SpawnedEnemy = nullptr;
}

