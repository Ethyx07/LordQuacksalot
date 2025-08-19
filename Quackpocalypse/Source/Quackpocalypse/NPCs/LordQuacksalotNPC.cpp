// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQuacksalotNPC.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Interactables/Portal.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

/**
 * The Intro NPC for LordQuacksalot. Runs his animations and logic for dialogue and the despawning functionality
 */

void ALordQuacksalotNPC::NextLineIndex() //Custom set for lord q and his animation set
{
	if(DialogueIndex == 0)
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Talk"]);
		return;
	}
	if(bTransformed) //After transforming no more animations except for his idle transform
	{
		return;
	}
	switch(InstanceIndex) //Checks through instance index (index of current dialogue row) and sets the animation depending on the index
	{
	case 0:
		CharacterFlipbook->SetFlipbook(FlipbookList["Talk"]);
		break;
	case 1:
		CharacterFlipbook->SetFlipbook(FlipbookList["Yell"]);
		break;
	case 2:
		CharacterFlipbook->SetFlipbook(FlipbookList["DrinkSoup"]);
		bWaiting = true; //Prevents continuing of dialogue until transformation is completed
		GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::Transformation, CharacterFlipbook->GetFlipbookLength() - 0.1, false);
		break;
	default:
			CharacterFlipbook->SetFlipbook(FlipbookList["Idle"]);
	}
}

void ALordQuacksalotNPC::EndDialogue()
{
	Super::EndDialogue();
	if(DialogueIndex == 2) //Only runs this animation on complete if main dialogue is completed
	{
		SetActorEnableCollision(false);
		CharacterFlipbook->SetFlipbook(FlipbookList["Vaporise"]);
		GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::Despawn, CharacterFlipbook->GetFlipbookLength() - 0.1, false);	
	}
}

void ALordQuacksalotNPC::Transformation() //Runs transformation function. Uses flipbooklength - 0.1 as without that it begins the animation again for 0.1s
{
	CharacterFlipbook->SetFlipbook(FlipbookList["Transform"]);
	GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::TransformComplete, CharacterFlipbook->GetFlipbookLength() - 0.1, false);
}

void ALordQuacksalotNPC::TransformComplete()
{
	CharacterFlipbook->SetFlipbook(FlipbookList["TransformIdle"]);
	bTransformed = true;
	bWaiting = false;
}

void ALordQuacksalotNPC::Despawn() //Custom despawn behaviour, makes portals for each level visible except for the boss portal
{
	TArray<AActor*> Portals;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APortal::StaticClass(), Portals);
	for(AActor* Portal : Portals)
	{
		if(Cast<APortal>(Portal)->bAppearOnStart)
		{
			Cast<APortal>(Portal)->BecomeVisible();
		}
	}
	Destroy();
}

void ALordQuacksalotNPC::SelectDialogue()
{
	if(PlayerActor)
	{
		if(Cast<APaperPlayer>(PlayerActor))
		{
			if(Cast<APaperPlayer>(PlayerActor)->bHasSoup) //If key item is collected, allow for main dialogue to play
			{
				DialogueIndex = 1;
				return;
			}
		}
	}
	DialogueIndex = 0; //Gives default dialogue if key item isnt collected
}
