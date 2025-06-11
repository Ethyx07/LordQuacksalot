// Fill out your copyright notice in the Description page of Project Settings.


#include "SandbagActor.h"

// Sets default values
ASandbagActor::ASandbagActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SandbagMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Sandbag Mesh"));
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

void ASandbagActor::Drop()
{
	SandbagMesh->SetSimulatePhysics(true);
	SandbagMesh->AddForce(FVector(0,0,20));
	UE_LOG(LogTemp,Warning, TEXT("DROPPED"))
}

