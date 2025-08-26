// Fill out your copyright notice in the Description page of Project Settings.


#include "TentacleComponent.h"

#include "Quackpocalypse/Environmental/PlatformActor.h"

UTentacleComponent::UTentacleComponent()
{
	
}

void UTentacleComponent::BeginPlay()
{
	Super::BeginPlay();
}


void UTentacleComponent::Attack()
{
	AddRelativeRotation(FRotator(90,0,0));
	
}
