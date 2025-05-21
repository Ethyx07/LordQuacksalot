// Fill out your copyright notice in the Description page of Project Settings.


#include "Lever.h"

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
	if(bActivated && !bAnimationFinished)
	{
		FRotator Rotation = LeverHandle->GetRelativeRotation();
		Rotation.Pitch += DeltaTime * Speed;
		if(Rotation.Pitch <= 20){
			LeverHandle->SetRelativeRotation(Rotation);
		}
		else
		{
			Rotation.Pitch = 20;
			LeverHandle->SetRelativeRotation(Rotation);
			bAnimationFinished = true;
			if(StealthManager)
			{
				StealthManager->BeginCinematic();
			}
		}
	}

}

void ALever::Interact_Implementation(AActor* Interactor)
{
	if(!bActivated)
	{
		bActivated = true;
		UE_LOG(LogTemp,Warning, TEXT ("Interact"))
		
	}
	
}

