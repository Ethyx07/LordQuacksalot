// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthLogicManager.h"

#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"

void AStealthLogicManager::OnLevelStart()
{
	Super::OnLevelStart();
	APaperPlayer* TempPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	TempPlayer->bFollowCamera = false;
	
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	LevelPlayer = GetWorld()->SpawnActor<AStealthPlayer>(PlayerClass);

	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy();

	LevelPlayer->FollowCamera = MainCamera;
	PlayerController->SetViewTargetWithBlend(LevelPlayer->FollowCamera, 0.5);
}

void AStealthLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
}

void AStealthLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
}
