// Fill out your copyright notice in the Description page of Project Settings.


#include "WestLogicManager.h"

#include "PaperPlayer.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

void AWestLogicManager::OnLevelStart()
{
	Super::OnLevelStart();
	UE_LOG(LogTemp, Warning, TEXT("Cowboy moments"))
	APaperPlayer* TempPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	TempPlayer->bFollowCamera = false;

	CurrentCamera = AreaData[CurrentAreaIndex].AreaCamera;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	LevelPlayer = GetWorld()->SpawnActor<AWesternPlayer>(PlayerClass);
	LevelPlayer->SetActorLocation(PlayerStart->GetActorLocation());
	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy();
	PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);

	LevelPlayer->SetAreaBounds(CurrentBounds);
}

void AWestLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
}

void AWestLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
}

FVector AWestLogicManager::GetCurrentCameraPos()
{
	if(CurrentCamera)
	{
		return CurrentCamera->GetActorLocation();
	}
	return FVector(0,0,0);
	
}


