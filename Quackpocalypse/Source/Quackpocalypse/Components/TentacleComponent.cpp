// Fill out your copyright notice in the Description page of Project Settings.


#include "TentacleComponent.h"

#include "Quackpocalypse/Environmental/PlatformActor.h"
/*
 * The custom tentacle component class used for the boss. Allows for attaching component with custom methods within it
 */
UTentacleComponent::UTentacleComponent()
{
	
}

void UTentacleComponent::BeginPlay()
{
	Super::BeginPlay();
	if(MaterialInterface) //Creates material instance for each tentacle
	{
		TentacleMaterial = UMaterialInstanceDynamic::Create(MaterialInterface, 0);
		if(TentacleMaterial)
		{
			SetMaterial(0,TentacleMaterial);
		}
	}
}


void UTentacleComponent::Attack()
{
	//AddWorldRotation(FRotator(90,0,0));
	bOnCooldown = true;
	UE_LOG(LogTemp, Warning, TEXT("%s"),  *GetName())
	SetFlipbook(AttackFlipbook);
	GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &UTentacleComponent::SetCooldownAnimation, GetFlipbookLength() - 0.1f, false); //Changes to cooldown flipbook when animation is completed
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &UTentacleComponent::ResetPosition, CooldownTime, false); //Changes to the inverse flipbook to retract the tentacle
}

void UTentacleComponent::ResetPosition()
{
	if(!bIsTrapped) //Tentacle does not reset its position if trapped
	{
		SetFlipbook(RetractFlipbook);
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &UTentacleComponent::SetDefaultAnimation, GetFlipbookLength() - 0.1f, false);
		bOnCooldown = false;	
	}
	
}

void UTentacleComponent::SetTrapped()
{
	bIsTrapped = true;
	if(TentacleMaterial) //Checks and sets tentacle colour if trapped (becomes greyscale)
	{
		TentacleMaterial->SetScalarParameterValue("bIsTrapped", 1);
	}
}

void UTentacleComponent::SetCooldownAnimation()
{
	SetFlipbook(CooldownFlipbook);
}

void UTentacleComponent::SetDefaultAnimation()
{
	SetFlipbook(DefaultFlipbook);
}
