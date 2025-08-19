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

void AStealthLogicManager::Tick(float DeltaSeconds)
{
	if(BossNPC)
	{
		if(!BossNPC->bTalking && BossNPC->bDialogueActive)
		{
			if(CinematicIndex == 4)
			{
				DestroyBoss();
			}
			else
			{
				EndCinematic();
			}
			BossNPC->bDialogueActive = false;
			
		}
	}
	else
	{
		if(CinematicIndex == 4)
		{
			CinematicIndex+=1;
			EndCinematic();
		}
	}

}

void AStealthLogicManager::BeginCinematic()
{
	LevelPlayer->GetCharacterMovement()->DisableMovement();
	LevelPlayer->bInCinematic = true;
	PlayerController->SetViewTargetWithBlend(CinematicCamera, 0.5);
	GetWorld()->GetTimerManager().SetTimer(LightsTimer, this, &AStealthLogicManager::DropBag, 1, false);
	LevelPlayer->PlayerPossessionState = PossessionState::Protected;
	
}

void AStealthLogicManager::DropBag()
{
	Sandbags[CinematicIndex]->Drop();
	GetWorld()->GetTimerManager().SetTimer(BossTimer, this, &AStealthLogicManager::UpdateBoss, BossDelay, false);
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
	if(BossNPC)
	{
		BossNPC->bDialogueActive = false;
	}
	
	CinematicIndex += 1;
}

void AStealthLogicManager::FinalCinematic()
{
	PentacleActor->StartAnimation();
	//GetWorld()->GetTimerManager().SetTimer(CinematicTimer, this, &AStealthLogicManager::EndCinematic, 3, false);
}

void AStealthLogicManager::UpdateBoss()
{
	BossNPC->DialogueIndex = CinematicIndex;
	BossNPC->bDialogueActive = true;
	BossNPC->Interact_Implementation(LevelPlayer);
}

void AStealthLogicManager::DestroyBoss()
{
	BossNPC->Despawn();
	if(PostProcessVolume)
	{
		PostProcessVolume->bEnabled = false;
	}
}


