// Fill out your copyright notice in the Description page of Project Settings.


#include "DirectorNPC.h"

void ADirectorNPC::SelectDialogue()
{
	if(!bInLobby)
	{
		DialogueIndex = 0;
	}
}
