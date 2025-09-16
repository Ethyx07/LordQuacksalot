// Fill out your copyright notice in the Description page of Project Settings.


#include "Lever.h"

/**
 * The Lever class used for interactions between a player and the world (programmed in animation for the level pulling)
 */
// Sets default values
ALever::ALever()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	LeverMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Lever Mesh"));
	LeverHandle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Lever Handle"));
	RootComponent = LeverMesh;
	LeverHandle->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ALever::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ALever::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(bReseting && !bAnimationFinished)
	{
		FRotator Rotation = LeverHandle->GetRelativeRotation();
		Rotation.Pitch -= DeltaTime * Speed;
		if(Rotation.Pitch > -20){
			LeverHandle->SetRelativeRotation(Rotation); //Rotates lever mesh until its less than 20 pitch (up position). Resets lever
		}
		else
		{
			Rotation.Pitch = -20;
			LeverHandle->SetRelativeRotation(Rotation);
			bAnimationFinished = true;
			bActivated = false;
			bReseting = false;
		}
		return;
	}
	if(bActivated && !bAnimationFinished) //Pulls the level on interaction
	{
		FRotator Rotation = LeverHandle->GetRelativeRotation();
		Rotation.Pitch += DeltaTime * Speed;
		if(Rotation.Pitch <= 20){
			LeverHandle->SetRelativeRotation(Rotation); //Rotates lever mesh until its greater than 20 pitch (down position)
		}
		else
		{
			Rotation.Pitch = 20;
			LeverHandle->SetRelativeRotation(Rotation);
			bAnimationFinished = true;
			if(LogicManager) //Ensures logic manager isnt null
			{
				LogicManager->LeverPulled(this); //By using worldlogicmanager lever pulled can now be used in any manager
			}
		}
		
	}

}

void ALever::Interact_Implementation(AActor* Interactor) //Implements interaction interface
{
	if(!bActivated)
	{
		bActivated = true;
		bAnimationFinished = false;
		PlayClick(); //Plays blueprint implemented audio on interact
	}
	
}

void ALever::ResetLever()
{
	bAnimationFinished = false; //Resets lever if it hasnt reached the pre-reqs in the logic manager
	bReseting = true;
}

