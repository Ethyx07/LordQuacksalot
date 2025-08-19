// Fill out your copyright notice in the Description page of Project Settings.


#include "SheriffNPC.h"

/**
 * The opening NPC for the West level. Interaction is required to begin level
 */

void ASheriffNPC::NextLineIndex()
{
	Super::NextLineIndex();
}

void ASheriffNPC::EndDialogue()
{
	Super::EndDialogue();
	WestLogicManager->StartAreaSpawning(); //Starts area spawning upon dialogue completion
	bMoveToLocation = true;
	CharacterFlipbook->SetFlipbook(FlipbookList["Fly"]);
	if(bEndCry) //Only after second instance of dialogue is this called
	{
		WestLogicManager->bEnemyCanSpawn = true; //All enemies begin spawning and level starts
		Destroy();
	}
}

void ASheriffNPC::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if(bMoveToLocation && FVector::Dist(GetActorLocation(), MoveToLocation) > 20) //Moves NPC away from player
	{
		FVector Direction = MoveToLocation -  GetActorLocation();
		Direction.Normalize();
		SetActorLocation(GetActorLocation() + Direction *  DeltaSeconds * Speed);
	}
	else if(FVector::Dist(GetActorLocation(), MoveToLocation) <= 20)
	{
		CharacterFlipbook->SetVisibility(false);
	}
	if(WestLogicManager->bBestieKilled) //Upon the bestie being killed the next instance of dialogue runs
	{
		bEndCry = true;
		WestLogicManager->bBestieKilled = false;
		DialogueIndex = 1;
		Interact_Implementation(PlayerActor);
	}
}
