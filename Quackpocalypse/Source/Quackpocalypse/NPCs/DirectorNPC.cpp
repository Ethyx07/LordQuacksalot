// Fill out your copyright notice in the Description page of Project Settings.


#include "DirectorNPC.h"

#include "Blueprint/UserWidget.h"

void ADirectorNPC::SelectDialogue()
{
	if(!bInLobby)
	{
		DialogueIndex = 0;
	}
}

void ADirectorNPC::EndDialogue()
{
	Super::EndDialogue();
	Play(CreditsMusicEvent);
	if(CreditWidget)
	{
		CreditWidget->AddToViewport(50);
	}
}
