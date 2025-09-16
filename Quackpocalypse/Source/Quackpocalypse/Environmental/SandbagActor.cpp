// Fill out your copyright notice in the Description page of Project Settings.


#include "SandbagActor.h"

/**
 * Sandbag Actor used for scripted drops. Primarily used in stealth level when player interacts with lever
 */

// Sets default values
ASandbagActor::ASandbagActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	SandbagMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sandbag Mesh"));
	RopeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Rope Mesh"));
	RopeMesh->SetupAttachment(SandbagMesh);
	RootComponent = SandbagMesh;
}

// Called when the game starts or when spawned
void ASandbagActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASandbagActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASandbagActor::Drop() //Activates physics and adds a downwards force to actor
{
	SandbagMesh->SetEnableGravity(true);
	SandbagMesh->SetSimulatePhysics(true);
	//SandbagMesh->AddForce(FVector(0,0,20));
	RopeMesh->SetVisibility(false);
}

