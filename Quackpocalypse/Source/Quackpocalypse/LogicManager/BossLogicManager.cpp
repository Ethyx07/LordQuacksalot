// Fill out your copyright notice in the Description page of Project Settings.


#include "BossLogicManager.h"
#include "Camera/CameraActor.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Interactables/Lever.h"
/*
 * Logic manager for the boss level. Controls stages of the level and logic for what actions boss/player can currently do
 */
void ABossLogicManager::OnLevelStart() //Gets old player and removes them from the world after spawning in the new player and possessing them
{
	Super::OnLevelStart();
	APaperPlayer* TempPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	TempPlayer->bFollowCamera = false;
	
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn; 
	LevelPlayer = GetWorld()->SpawnActor<ABossPlayer>(PlayerClass, Params);

	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy();

	LevelPlayer->SetActorLocation(PlayerStart->GetActorLocation());
	LevelPlayer->FollowCamera = MainCamera;
	PlayerController->SetViewTargetWithBlend(LevelPlayer->FollowCamera, 0.5);
}

void ABossLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
	if(Boss) //Stops this check if boss is already dead
	{
		LevelPlayer->GetCharacterMovement()->DisableMovement();
		UpdateStage(LevelIndex); //Checks which stage of the boss has been defeated and updates the logic/section of level
		LevelIndex++;
		CurrentState = static_cast<ELevelState>(LevelIndex); //Updates current level state to that of the level index
		if(CurrentState == ELevelState::Sneak)
		{
			LevelPlayer->bInStageTwo = true;
			PlayerController->ClientSetRotation(FRotator(0,0,0), false);
		}
		else
		{
			LevelPlayer->bInStageTwo = false;
		}
		LevelPlayer->GetCharacterMovement()->MovementMode = MOVE_Walking;
	}
	
}

void ABossLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
	LevelIndex = 0; //Resets index to 0 so boss fight starts again
	CurrentState = ELevelState::Platform;
}

void ABossLogicManager::LeverPulled(ALever* LeverPulled)
{
	
	if(!Boss->UpdateTentacleStatus(LeverConnections[LeverPulled]))//returns true or false if tentacle becomes trapped.
	{
		LeverPulled->ResetLever();
	}
	
}


void ABossLogicManager::UpdateStage(int Index) //Used to update the stage of the boss fight, index starts at 0 but this is only called from 1 onwards
{
	if(Index != 1) //On final section player falls directly to ground, no teleporting required
	{
		LevelPlayer->SetActorLocation(PlayerSpawn[Index]->GetActorLocation());
	}
	
	switch(Index) //Based on the stage, different floors will "break" thereby being hidden and collisions removed
	{
	case 0: Stage1Floor->SetActorHiddenInGame(true); Stage1Floor->SetActorEnableCollision(false); BlockingVolume->Destroy(); break;
	case 1:  Stage2Floor->SetActorHiddenInGame(true); Stage2Floor->SetActorEnableCollision(false); break;
	case 2: Stage1Floor->SetActorHiddenInGame(false); Stage1Floor->SetActorEnableCollision(true);
		BossMusic->AudioComponent->Stop();
		GetWorld()->GetTimerManager().SetTimer(BossDefeatTimer, this, &ABossLogicManager::StartFinalCutscene, 5, false); break;
	default: break;
	}
	if(Boss && Index <= 1) //When index is greater than this boss doesnt need to be moved
	{
		Boss->SetActorLocation(EnemySpawn[Index]->GetActorLocation());
		if(Index == 1) //Final stage section makes boss larger
		{
			Boss->SetActorScale3D(FVector(15,15,15));
		}
	}
	
	
}

void ABossLogicManager::StartFinalCutscene()
{
	LevelPlayer->GetCharacterMovement()->DisableMovement();
	DirectorNPC->Interact_Implementation(LevelPlayer);
	GetWorld()->GetTimerManager().SetTimer(BossDefeatTimer, this, &ABossLogicManager::EndFinalCutscene, 103, false);
}

void ABossLogicManager::EndFinalCutscene()
{
	LevelPlayer->GetCharacterMovement()->MovementMode = MOVE_Walking;
}

void ABossLogicManager::ResetPlayerPosition()
{
	if(CurrentState != ELevelState::Sneak) //Stops resetting the player to the start in the stealth level as that has checkpoints throughout its section
	{
		LevelPlayer->SetActorLocation(PlayerSpawn[LevelIndex-1]->GetActorLocation()); //-1 as the LevelIndex adds 1 after entering the new section
	}
	else
	{
		LevelPlayer->SetActorLocation(CurrentCheckpoint->GetActorLocation());
	}
	LevelPlayer->bDamageable = true;
}

void ABossLogicManager::SetCheckpoint(ACheckpoint* Checkpoint)
{
	CurrentCheckpoint = Checkpoint;
	if(Boss)
	{
		Boss->TargetPoints = CurrentCheckpoint->AttackPoints; //Sets the bosses target points for its search to the ones the current checkpoint uses
	}
}


