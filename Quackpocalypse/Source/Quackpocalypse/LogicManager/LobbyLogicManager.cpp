// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyLogicManager.h"

#include "WorldInstance.h"
#include "GameFramework/PlayerStart.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Quackpocalypse/Interactables/Portal.h"


/*
 * The logic manager for the lobby area. Mainly needed for the return cleanup on level complete/level fail. The brains for the lobby and controller for reaching the fina
 */
void ALobbyLogicManager::OnLevelStart()
{
	Super::OnLevelStart();
	
}

void ALobbyLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
}

void ALobbyLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
}

void ALobbyLogicManager::OnLevelReturn() //Custom return logic as opposed to the on level start as it requires a few different checks and changes/cleanup
{
	APaperPlayer* TempPlayer =  Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Player = GetWorld()->SpawnActor<APaperPlayer>(PlayerClass, Params);
	Player->SetActorLocation(PlayerStart->GetActorLocation());
	PlayerController->Possess(Player); //Destroys old player and creates the new one
	TempPlayer->Destroy();
	Player->FollowCamera = MainCamera;
	PlayerController->SetViewTargetWithBlend(Player->FollowCamera, 0.5);
	if(CheckLevelCompletion()) //Returns true if all levels aside from boss have been beaten
	{
		UnlockBossLevel();
	}
	if(PlayerController) //Fixing return to lobby bug
	{
		// Allow movement and camera input again
		PlayerController->SetIgnoreMoveInput(false);
		PlayerController->SetIgnoreLookInput(false);

		// Reset input mode to gameplay only
		FInputModeGameOnly InputMode;
		PlayerController->SetInputMode(InputMode);
		PlayerController->bShowMouseCursor = false;
	}
	
}

bool ALobbyLogicManager::CheckLevelCompletion()
{
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    	for( TPair<FString, bool> LevelStatus : WorldInstance->CompletedLevels) //Loops through all levels in the map.
    	{
    		FString LevelKey = LevelStatus.Key;
    		bool bIsComplete = LevelStatus.Value;
    		if(!bIsComplete) //If any level is false it returns false
    		{
    			return false;
    		}
    	}
    	return true; //If it escapes the for loop returns true as this means none in the loop were false
}

void ALobbyLogicManager::UnlockBossLevel()
{
	if(BossPortal) //Boss portal becomes visible/collision enabled
	{
		BossPortal->BecomeVisible();
	}
}

void ALobbyLogicManager::StartHintTimer(ELevelState Stage, int Count)
{
	GetWorld()->GetTimerManager().SetTimer(NPCHintTimer, [this, Stage, Count]()
		{
			ActivateBossHint(Stage, Count);
		}, 2.5f, false);
}

void ALobbyLogicManager::ActivateBossHint(ELevelState Stage, int Count) //Activates the specific boss hint depending on number of deaths and section died at
{
	if(Count >= 2 && Count < 4)
	{
		DirectorNPC->DialogueIndex = Count;
		switch(Stage)
		{
		case ELevelState::Platform: DirectorNPC->NPCName = "PlatHint"; break;
		case ELevelState::Sneak: DirectorNPC->NPCName = "SneakHint"; break;
		case ELevelState::Run: DirectorNPC->NPCName = "RunHint"; break;
		default: break;
		}
		DirectorNPC->Interact_Implementation(Player);
	}
}

