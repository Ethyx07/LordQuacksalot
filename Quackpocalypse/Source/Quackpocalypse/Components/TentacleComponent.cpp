// Fill out your copyright notice in the Description page of Project Settings.


#include "TentacleComponent.h"

#include "Quackpocalypse/Environmental/PlatformActor.h"

UTentacleComponent::UTentacleComponent()
{
	
}

void UTentacleComponent::BeginPlay()
{
	Super::BeginPlay();
	if(MaterialInterface)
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
	if(TentacleMaterial)
	{
		TentacleMaterial->SetScalarParameterValue("bIsTrapped", 1);
		UE_LOG(LogTemp,Warning, TEXT("Attacking: %s"), *GetName())
	}
}
