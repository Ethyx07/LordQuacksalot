// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQuacksalotNPC.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Interactables/Portal.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

/*
void ALordQuacksalotNPC::Interact_Implementation(AActor* Interactor)
{
	Super::Interact_Implementation(Interactor);
}
*/

void ALordQuacksalotNPC::NextLineIndex()
{
	if(DialogueIndex == 0)
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Talk"]);
		return;
	}
	if(bTransformed)
	{
		return;
	}
	switch(InstanceIndex)
	{
	case 0:
		CharacterFlipbook->SetFlipbook(FlipbookList["Talk"]);
		break;
	case 1:
		CharacterFlipbook->SetFlipbook(FlipbookList["Yell"]);
		break;
	case 2:
		CharacterFlipbook->SetFlipbook(FlipbookList["DrinkSoup"]);
		bWaiting = true;
		GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::Transformation, CharacterFlipbook->GetFlipbookLength() - 0.1, false);
		break;
	default:
			CharacterFlipbook->SetFlipbook(FlipbookList["Idle"]);
	}
}

void ALordQuacksalotNPC::EndDialogue()
{
	Super::EndDialogue();
	if(Cast<APaperPlayer>(PlayerActor)->bHasSoup)
	{
		SetActorEnableCollision(false);
		CharacterFlipbook->SetFlipbook(FlipbookList["Vaporise"]);
		GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::Despawn, CharacterFlipbook->GetFlipbookLength() - 0.1, false);	
	}
}

void ALordQuacksalotNPC::Transformation()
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

void ALordQuacksalotNPC::Despawn()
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
			if(Cast<APaperPlayer>(PlayerActor)->bHasSoup)
			{
				DialogueIndex = 1;
				return;
			}
		}
	}
	DialogueIndex = 0;
}
