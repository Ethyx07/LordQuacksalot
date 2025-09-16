// Fill out your copyright notice in the Description page of Project Settings.


#include "BossPlayer.h"

void ABossPlayer::Interact()
{
	Super::Interact();
	if(!bInDialogue)
	{
		DialogueFinished();	
	}
	
}
