// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthLogicManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraActor.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Kismet/GameplayStatics.h"


/*
 * The logic manager for the stealth level. Controls the cinematics and the sandbacgs. The brains of the Stealth Theatre level
 */
void AStealthLogicManager::OnLevelStart()
{
	Super::OnLevelStart();
	APaperPlayer* TempPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	TempPlayer->bFollowCamera = false;
	
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	LevelPlayer = GetWorld()->SpawnActor<AStealthPlayer>(PlayerClass, Params);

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

void AStealthLogicManager::LeverPulled(ALever* LeverPulled)
{
	BeginCinematic();
}

void AStealthLogicManager::Tick(float DeltaSeconds)
{
	UpdateFogDensity();
	if(BossNPC)
	{
		if(!BossNPC->bTalking && BossNPC->bDialogueActive) //Waits for boss to have finished its line but still in the dialogue/cinematic
		{
			if(CinematicIndex == 4)
			{
				DestroyBoss(); //Final stage of level occurs at index 4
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
	BossNPC->bInCinematic = true;
	LevelPlayer->GetCharacterMovement()->DisableMovement();
	LevelPlayer->bInCinematic = true;
	PlayerController->SetViewTargetWithBlend(CinematicCamera, 0.5); //Blends camera to the cinematic one
	GetWorld()->GetTimerManager().SetTimer(LightsTimer, this, &AStealthLogicManager::DropBag, 1, false); //Waits for cinematic camera to reach before dropping the sandbag
	LevelPlayer->PlayerPossessionState = PossessionState::Protected; //Player is protected so they cannot be targeted during cinematic
	
}

void AStealthLogicManager::DropBag()
{
	Sandbags[CinematicIndex]->Drop(); //Drops the bag at the current index
	GetWorld()->GetTimerManager().SetTimer(BossTimer, this, &AStealthLogicManager::UpdateBoss, BossDelay, false);
	if(CinematicIndex == 4) //Final cinematic index
	{
		GetWorld()->GetTimerManager().SetTimer(CinematicTimer, this, &AStealthLogicManager::FinalCinematic, 1.5, false);
	}
	
}

void AStealthLogicManager::EndCinematic() //Finishes the cinematic and allows player to move and be targeted by enemies again
{
	PlayerController->SetViewTargetWithBlend(LevelPlayer->FollowCamera, 0.5);
	LevelPlayer->GetCharacterMovement()->MovementMode = MOVE_Walking;
	LevelPlayer->PlayerPossessionState = PossessionState::Neutral;
	LevelPlayer->bInCinematic = false;
	if(BossNPC)
	{
		BossNPC->bDialogueActive = false;
		BossNPC->bInCinematic = false;
	}
	
	CinematicIndex += 1;
}

void AStealthLogicManager::FinalCinematic() //Pentacle animation begins upon reaching the final cinematic
{
	PentacleActor->StartAnimation();
}

void AStealthLogicManager::UpdateBoss()
{
	BossNPC->DialogueIndex = CinematicIndex; //Cinematic index and dialogue index are tied together
	BossNPC->bDialogueActive = true;
	BossNPC->Interact_Implementation(LevelPlayer); //Acts as if the player was interacting with the boss
}

void AStealthLogicManager::DestroyBoss()
{
	BossNPC->Despawn();
	if(PostProcessVolume)
	{
		PostProcessVolume->bEnabled = false; //Disables the PPE effect which returns colour to the level
		TArray<AActor*> GhostArray;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGhostEnemy::StaticClass(), GhostArray);
		for(AActor* Ghost : GhostArray) //Upon boss being defeated all enemies become friendly
		{
			Cast<AGhostEnemy>(Ghost)->bFriendly = true;
			Cast<AGhostEnemy>(Ghost)->BecomeVisible();
		}
	}
}

void AStealthLogicManager::UpdateFogDensity()
{
	if(LevelPlayer)
	{
		float Distance = LevelPlayer->GetDistanceTo(BlockingVolume);
		FogHeight->GetComponent()->SetFogDensity(Distance/DensityDivider);	
	}
	
}


