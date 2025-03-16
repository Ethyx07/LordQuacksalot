// Fill out your copyright notice in the Description page of Project Settings.


#include "WesternPlayer.h"



void AWesternPlayer::Tick(float DeltaSeconds)
{
	if(GetVelocity().X == 0 && GetVelocity().Y == 0)
	{
		if(IdleFlipbook)
		{
			FlipbookComponent->SetFlipbook(IdleFlipbook);
		}
	}
}
