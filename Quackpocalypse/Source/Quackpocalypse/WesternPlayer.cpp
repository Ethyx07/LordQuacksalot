// Fill out your copyright notice in the Description page of Project Settings.

#include "WesternPlayer.h"
#include "Engine/TriggerBox.h"


void AWesternPlayer::Tick(float DeltaSeconds)
{
	if(GetVelocity().X == 0 && GetVelocity().Y == 0)
	{
		if(IdleFlipbook)
		{
			FlipbookComponent->SetFlipbook(IdleFlipbook);
		}
	}
	if(CurrentBounds)
	{
		FVector Origin;
		FVector BoxExtent;
		FVector NewLocation = GetActorLocation();

		CurrentBounds->GetActorBounds(false, Origin, BoxExtent);
		
		
		NewLocation.Y = FMath::Clamp(NewLocation.Y, Origin.Y - (BoxExtent.Y/2), Origin.Y + (BoxExtent.Y/2));
		NewLocation.X = FMath::Clamp(NewLocation.X, Origin.X - (BoxExtent.X/2), Origin.X + (BoxExtent.X/2));
		SetActorLocation(NewLocation);
	}
	
}

void AWesternPlayer::SetAreaBounds(ATriggerBox* Bounds)
{
	CurrentBounds = Bounds;
}
