// Fill out your copyright notice in the Description page of Project Settings.


#include "ConveyerBelt.h"
/**
 * Conveyer Belt Class used for final boss fight. Only used in setup so that values such as speed can later be changed by other classes/logic managers
 */

// Sets default values
AConveyerBelt::AConveyerBelt()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ActorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Belt Mesh"));
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));
	DirectionalArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Directional Arrow"));

	ActorMesh->SetupAttachment(RootComponent);
	CollisionBox->SetupAttachment(ActorMesh);
	DirectionalArrow->SetupAttachment(ActorMesh);
}

// Called when the game starts or when spawned
void AConveyerBelt::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AConveyerBelt::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

