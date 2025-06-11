// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthLogicManager.h"
#include "GameFramework/CharacterMovementComponent.h"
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

    LevelPlayer->SetActorLocation(PlayerStart->GetActorLocation());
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

void AStealthLogicManager::BeginCinematic()
{
	LevelPlayer->GetCharacterMovement()->DisableMovement();
	LevelPlayer->bInCinematic = true;
	PlayerController->SetViewTargetWithBlend(CinematicCamera, 0.5);
	GetWorld()->GetTimerManager().SetTimer(LightsTimer, this, &AStealthLogicManager::DropBag, 1, false);
	LevelPlayer->PlayerPossessionState = PossessionState::Protected;
	if(CinematicIndex != 4)
	{
		GetWorld()->GetTimerManager().SetTimer(CinematicTimer, this, &AStealthLogicManager::EndCinematic, 3, false);
	}
	
	
	
}

void AStealthLogicManager::DropBag()
{
	Sandbags[CinematicIndex]->Drop();
	if(CinematicIndex == 4)
	{
		GetWorld()->GetTimerManager().SetTimer(CinematicTimer, this, &AStealthLogicManager::FinalCinematic, 1.5, false);
	}
	
}

void AStealthLogicManager::EndCinematic()
{
	PlayerController->SetViewTargetWithBlend(LevelPlayer->FollowCamera, 0.5);
	LevelPlayer->GetCharacterMovement()->MovementMode = MOVE_Walking;
	LevelPlayer->PlayerPossessionState = PossessionState::Neutral;
	LevelPlayer->bInCinematic = false;
	CinematicIndex += 1;
}

void AStealthLogicManager::FinalCinematic()
{
	PentacleActor->StartAnimation();
	GetWorld()->GetTimerManager().SetTimer(CinematicTimer, this, &AStealthLogicManager::EndCinematic, 5, false);
}


