// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQuacksalotNPC.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Interactables/Portal.h"

/*
void ALordQuacksalotNPC::Interact_Implementation(AActor* Interactor)
{
	Super::Interact_Implementation(Interactor);
}
*/

void ALordQuacksalotNPC::NextLineIndex()
{
	if(bTransformed)
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["TransformIdle"]);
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
		GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::Transformation, CharacterFlipbook->GetFlipbookLength() - 0.1, false);
		break;
	default:
			CharacterFlipbook->SetFlipbook(FlipbookList["Idle"]);
	}
}

void ALordQuacksalotNPC::EndDialogue()
{
	Super::EndDialogue();
	CharacterFlipbook->SetFlipbook(FlipbookList["Vaporise"]);
	GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::Despawn, CharacterFlipbook->GetFlipbookLength() - 0.1, false);
}

void ALordQuacksalotNPC::Transformation()
{
	CharacterFlipbook->SetFlipbook(FlipbookList["Transform"]);
	bTransformed = true;
	GetWorld()->GetTimerManager().SetTimer(TransformTimer, this, &ALordQuacksalotNPC::NextLineIndex, CharacterFlipbook->GetFlipbookLength() - 0.1, false);
}

void ALordQuacksalotNPC::Despawn()
{
	TArray<AActor*> Portals;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APortal::StaticClass(), Portals);
	for(AActor* Portal : Portals)
	{
		Portal->SetActorLocation(Portal->GetActorLocation() + FVector(0,0, 260));
	}
	Destroy();
}
