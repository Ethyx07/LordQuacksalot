// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODAmbientSound.h"
#include "WorldLogicManager.h"
#include "LevelStateEnum.h"
#include "Engine/BlockingVolume.h"
#include "Quackpocalypse/Enemy/LordQBoss.h"
#include "Quackpocalypse/Environmental/Checkpoint.h"
#include "Quackpocalypse/Environmental/PlatformActor.h"
#include "Engine/StaticMeshActor.h"
#include "Quackpocalypse/NPCs/DirectorNPC.h"
#include "BossLogicManager.generated.h"

/**
 * 
 */



UCLASS()
class QUACKPOCALYPSE_API ABossLogicManager : public AWorldLogicManager
{
	GENERATED_BODY()

public:
	virtual void OnLevelStart() override;
	virtual void CheckWinCondition() override;
	virtual void OnLevelEnd() override;
	virtual void LeverPulled(ALever* LeverPulled) override;
	void UpdateStage(int Index);
	void StartFinalCutscene();
	void EndFinalCutscene();
	UFUNCTION(BlueprintCallable)
	void ResetPlayerPosition();

	UFUNCTION(BlueprintCallable)
	void SetCheckpoint(ACheckpoint* Checkpoint);
	

	ABossPlayer* LevelPlayer;
	APlayerController* PlayerController;

	UPROPERTY(EditAnywhere)
	ACameraActor* MainCamera;

	UPROPERTY(EditAnywhere)
	TMap<ALever*, APlatformActor*> LeverConnections;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ALordQBoss* Boss;

	UPROPERTY(EditAnywhere)
	TArray<AActor*> PlayerSpawn;

	UPROPERTY(EditAnywhere)
	AStaticMeshActor* Stage2Floor;

	UPROPERTY(EditAnywhere)
	AStaticMeshActor* Stage1Floor;

	UPROPERTY(EditAnywhere)
	ABlockingVolume* BlockingVolume;

	UPROPERTY(EditAnywhere)
	TArray<AActor*> EnemySpawn;

	UPROPERTY(EditAnywhere)
	FRotator StageTwoOrientation;

	UPROPERTY(EditAnywhere)
	ADirectorNPC* DirectorNPC;

	UPROPERTY(EditAnywhere)
	AFMODAmbientSound* BossMusic;

	int LevelIndex = 0;

	ACheckpoint* CurrentCheckpoint;

	ELevelState CurrentState = static_cast<ELevelState>(0);
	FTimerHandle BossDefeatTimer;
	
};
