// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostBossNPC.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/StealthLogicManager.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Player/StealthPlayer.h"

void AGhostBossNPC::Interact_Implementation(AActor* Interactor)
{
	if(!bWaiting && bDialogueActive)
	{
		NextLineIndex();
		bTalking = true;
		PlayerActor = Interactor;
		if(NPCDialogueTable)
		{
			TArray<FDialogueRow*> Rows;
			NPCDialogueTable->GetAllRows(TEXT("Gathering Rows"), Rows);
			for(FDialogueRow* Row : Rows)
			{
				if(Row->Name == NPCName && Row->Index == DialogueIndex)
				{
					DialogueList = Row->Dialogue;
					DialogueEffects = Row->TextEffectSet;
					APaperPlayer* Player = Cast<APaperPlayer>(Interactor);
					Player->DialogueWidget->CurrentNPC = this;
					Player->PaperPlayerWidget->HideInteract();
					Player->DialogueWidget->UpdateText(DialogueList[InstanceIndex]);
					Player->DialogueStarted();
					Player->GetCharacterMovement()->DisableMovement();
					return;
				}
			}
		}
	}
}

void AGhostBossNPC::NextLineIndex()
{
	if(FlipbookList.Contains("Hurt"))
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Hurt"]);
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &AGhostBossNPC::ResetAnimation,CharacterFlipbook->GetFlipbookLength() - 0.1, false);
	}
}

void AGhostBossNPC::ResetAnimation()
{
	if(FlipbookList.Contains("Idle"))
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Idle"]);
	}
}

void AGhostBossNPC::Despawn()
{
	if(FlipbookList.Contains("Die"))
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Die"]);
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &AGhostBossNPC::SpawnTrophy,CharacterFlipbook->GetFlipbookLength() - 0.1, false);
	}
}

void AGhostBossNPC::SpawnTrophy()
{
	CharacterFlipbook->SetLooping(false);
	if(!MainPlayer)
	{
		MainPlayer = Cast<AStealthPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	}
	FVector TrophySpawnLocation = GetActorLocation();
	FRotator SpawnRotation = MainPlayer->FlipbookComponent->GetRelativeRotation();
	GetWorld()->SpawnActor(TrophyClass, &TrophySpawnLocation, &SpawnRotation);
	Cast<AStealthLogicManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AStealthLogicManager::StaticClass()))->BossNPC = nullptr;
	Destroy();
}
