// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WorldLogicManager.h"
#include "Quackpocalypse/Enemy/LordQBoss.h"
#include "Quackpocalypse/Environmental/Checkpoint.h"
#include "Quackpocalypse/Environmental/PlatformActor.h"
#include "BossLogicManager.generated.h"

/**
 * 
 */

enum class ELevelState
{
	Platform = 0,
	Sneak = 1,
	Run = 2
};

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
	TArray<AActor*> EnemySpawn;

	UPROPERTY(EditAnywhere)
	FRotator StageTwoOrientation;

	int LevelIndex = 0;

	ACheckpoint* CurrentCheckpoint;

	ELevelState CurrentState = static_cast<ELevelState>(0);
	
};
