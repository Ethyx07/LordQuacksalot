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
	GetWorld()->GetTimerManager().SetTimer(CooldownTimer, this, &UTentacleComponent::ResetPosition, 5, false);
}

void UTentacleComponent::ResetPosition()
{
	if(!bIsTrapped) //Tentacle does not reset its position if trapped
	{
		//AddWorldRotation(FRotator(-90,0,0));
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
