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
	bOnCooldown = true;
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &UTentacleComponent::ResetPosition, 5, false);
	
}

void UTentacleComponent::ResetPosition()
{
	if(!bIsTrapped) //Tentacle does not reset its position if trapped
	{
		AddRelativeRotation(FRotator(-90,0,0));
		bOnCooldown = false;	
	}
	
}
