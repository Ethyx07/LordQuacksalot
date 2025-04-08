// Fill out your copyright notice in the Description page of Project Settings.


#include "Spawner.h"

// Sets default values
ASpawner::ASpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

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
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
	  HitResult,
	  StartLocation,
	  EndLocation,
	  ECC_Visibility, // Use visibility channel for hits
	  QueryParams
  );
	DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, -1.0, 0, 2.0);
	return HitResult.ImpactPoint;
}

AActor* ASpawner::SpawnEnemy()
{
	if(SpawnedEnemy == nullptr)
	{
		FVector SpawnLocation = GetActorLocation();
		FRotator SpawnRotation = GetActorRotation();
		UE_LOG(LogTemp, Warning, TEXT("%f"), SpawnFloor.Z)
		SpawnLocation.Z = SpawnFloor.Z;
		SpawnedEnemy = GetWorld()->SpawnActor(EnemyClass, &SpawnLocation, &SpawnRotation);
		return SpawnedEnemy;
	}
	return nullptr;
}

void ASpawner::ResetSpawner()
{
	SpawnedEnemy = nullptr;
}

