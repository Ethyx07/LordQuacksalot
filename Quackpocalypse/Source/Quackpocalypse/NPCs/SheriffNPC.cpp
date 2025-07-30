// Fill out your copyright notice in the Description page of Project Settings.


#include "SheriffNPC.h"

void ASheriffNPC::NextLineIndex()
{
	Super::NextLineIndex();
}

void ASheriffNPC::EndDialogue()
{
	Super::EndDialogue();
	WestLogicManager->StartAreaSpawning();
	bMoveToLocation = true;
	CharacterFlipbook->SetFlipbook(FlipbookList["Fly"]);
	if(bEndCry)
	{
		WestLogicManager->bEnemyCanSpawn = true;
		Destroy();
	}
}

void ASheriffNPC::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if(bMoveToLocation && FVector::Dist(GetActorLocation(), MoveToLocation) > 20)
	{
		FVector Direction = MoveToLocation -  GetActorLocation();
		Direction.Normalize();
		SetActorLocation(GetActorLocation() + Direction *  DeltaSeconds * Speed);
	}
	if(WestLogicManager->bBestieKilled)
	{
		bEndCry = true;
		WestLogicManager->bBestieKilled = false;
		DialogueIndex = 1;
		Interact_Implementation(PlayerActor);
	}
}
