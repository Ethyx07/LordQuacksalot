// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyLogicManager.h"

#include "WorldInstance.h"
#include "GameFramework/PlayerStart.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Interactables/Portal.h"
#include "Quackpocalypse/NPCs/LordQuacksalotNPC.h"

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

void ALobbyLogicManager::OnLevelReturn()
{
	APaperPlayer* TempPlayer =  Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	Player = GetWorld()->SpawnActor<APaperPlayer>(PlayerClass);
	Player->SetActorLocation(PlayerStart->GetActorLocation());
	TempPlayer->GetController()->Possess(Player);
	TempPlayer->Destroy();
	PlayerController->SetViewTargetWithBlend(Player->FollowCamera, 0.5);

	if(CheckLevelCompletion())
	{
		UnlockBossLevel();
	}
	
}

bool ALobbyLogicManager::CheckLevelCompletion()
{
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    	for( TPair<FString, bool> LevelStatus : WorldInstance->CompletedLevels)
    	{
    		FString LevelKey = LevelStatus.Key;
    		bool bIsComplete = LevelStatus.Value;
    		if(!bIsComplete)
    		{
    			return false;
    		}
    	}
    	return true;
}

void ALobbyLogicManager::UnlockBossLevel()
{
	if(BossPortal)
	{
		BossPortal->BecomeVisible();
	}
}
