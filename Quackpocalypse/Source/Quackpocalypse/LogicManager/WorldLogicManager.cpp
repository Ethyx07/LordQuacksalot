// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldLogicManager.h"

#include "Quackpocalypse/Interactables/Lever.h"

/*
 Default World Logic Manager class. Used as the base class as it allows for the world instance to search for actors of this class and still have their own level based code logic
 Class is abstracted for this reason
*/
// Sets default values
AWorldLogicManager::AWorldLogicManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWorldLogicManager::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWorldLogicManager::OnLevelStart()
{
	
}

void AWorldLogicManager::CheckWinCondition()
{
}

void AWorldLogicManager::OnLevelEnd()
{
}

void AWorldLogicManager::LeverPulled(ALever* LeverPulled)
{
}

// Called every frame
void AWorldLogicManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

