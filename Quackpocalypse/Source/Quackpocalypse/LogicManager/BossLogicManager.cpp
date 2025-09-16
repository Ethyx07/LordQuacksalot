// Fill out your copyright notice in the Description page of Project Settings.


#include "BossLogicManager.h"
#include "Camera/CameraActor.h"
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
	LevelPlayer = GetWorld()->SpawnActor<APaperPlayer>(PlayerClass);

	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy();

	LevelPlayer->SetActorLocation(PlayerStart->GetActorLocation());
	LevelPlayer->FollowCamera = MainCamera;
	PlayerController->SetViewTargetWithBlend(LevelPlayer->FollowCamera, 0.5);
}

void ABossLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
}

void ABossLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
}

void ABossLogicManager::LeverPulled(ALever* LeverPulled)
{
	UE_LOG(LogTemp, Warning, TEXT("%s lever and %s platform"), *LeverPulled->GetName(), *LeverConnections[LeverPulled]->GetName())
	if(!Boss->UpdateTentacleStatus(LeverConnections[LeverPulled]))//returns true or false if tentacle becomes trapped.
	{
		LeverPulled->ResetLever();
	}
	
}
