// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostBossNPC.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/StealthLogicManager.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Player/StealthPlayer.h"

/**
 * The Ghost Boss NPC for the Stealth Level. Has an alternative interaction for its dialogue and instead the dialogue is activated externally
 */

void AGhostBossNPC::BeginPlay()
{
	Super::BeginPlay();
	StartingRotation = CharacterFlipbook->GetRelativeRotation();
	if(BossWidgetClass) //Adds boss ui to player screen once spawned
		{
		BossUI = Cast<UBossBarWidget>(CreateWidget(GetWorld()->GetFirstPlayerController(), BossWidgetClass));
			if(BossUI)
			{
				BossUI->AddToViewport();
				BossUI->SetupUI(BossHealth);
				BossUI->UpdateUIColour(FColor::Blue);
			
			}
		}
}


void AGhostBossNPC::Interact_Implementation(AActor* Interactor)
{
	if(!bWaiting && bDialogueActive) //Only able to use this interaction when dialogue is already active. Dialogue for this NPC isnt activated by talking to them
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
				if(Row->Name == NPCName && Row->Index == DialogueIndex)  //Gets all rows with the same name and then specifically stores the row that shares the dialogue index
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

void AGhostBossNPC::NextLineIndex() //Plays at each time the player hits the boss with the sandbags
{
	if(FlipbookList.Contains("Hurt"))
	{
		if(!bLastLine) //Since by default next line index is called upon completing a line of dialogue too, fixes 2hp lost each cinematic
		{
			BossHealth -= 1;
			if(BossUI)
			{
				BossUI->UpdateUI(BossHealth); //Displays boss "health" aka the remaining levers needed to be pressed
			}
			bLastLine = true;
		}
		else
		{
			bLastLine = false;
		}
		
		CharacterFlipbook->SetFlipbook(FlipbookList["Hurt"]);
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &AGhostBossNPC::ResetAnimation,CharacterFlipbook->GetFlipbookLength() - 0.1, false);
	}
}

void AGhostBossNPC::Tick(float DeltaSeconds)
{
	if(!bInCinematic)
	{
		Super::Tick(DeltaSeconds);
	}
	else
	{
		CharacterFlipbook->SetRelativeRotation(StartingRotation); //Sets rotation to face cinematic camera when in the cinematics
	}
	if(BossUI)
	{
		if(!BossUI->IsInViewport() && !bDying) //Prevents it from reappearing when boss is dying
		{
			BossUI->AddToViewport();
		}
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
		if(BossUI)
		{
			bDying = true;
			BossUI->RemoveFromViewport();
		}
		GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &AGhostBossNPC::SpawnTrophy,CharacterFlipbook->GetFlipbookLength() - 0.1, false);
	}
}

void AGhostBossNPC::SpawnTrophy() //Spawns the level trophy upon defeating this boss. Destroying itself after spowning it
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
