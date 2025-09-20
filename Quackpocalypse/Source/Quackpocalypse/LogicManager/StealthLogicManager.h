// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WorldLogicManager.h"
#include "Engine/BlockingVolume.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SpotLight.h"
#include "Quackpocalypse/Environmental//Pentacle.h"
#include "Quackpocalypse/Environmental/SandbagActor.h"
#include "Quackpocalypse/NPCs/GhostBossNPC.h"
#include "Quackpocalypse/Player/StealthPlayer.h"
#include "StealthLogicManager.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AStealthLogicManager : public AWorldLogicManager
{
	GENERATED_BODY()
public:
	virtual void OnLevelStart() override;
	virtual void CheckWinCondition() override;
	virtual void OnLevelEnd() override;
	virtual void LeverPulled(ALever* LeverPulled) override;

	virtual void Tick(float DeltaSeconds) override;

	void BeginCinematic();
	void DropBag();
	void EndCinematic();
	void FinalCinematic();

	void UpdateBoss();
	void DestroyBoss();
	void UpdateFogDensity();
	

	int CinematicIndex = 0;

	FTimerHandle CinematicTimer;
	FTimerHandle LightsTimer;
	FTimerHandle BossTimer;

	AStealthPlayer* LevelPlayer;
	APlayerController* PlayerController;

	UPROPERTY(EditAnywhere)
	ACameraActor* MainCamera;

	UPROPERTY(EditAnywhere)
	ACameraActor* CinematicCamera;

	UPROPERTY(EditAnywhere)
	APentacle* PentacleActor;

	UPROPERTY(EditAnywhere)
	float BossDelay = 0.8f;
	UPROPERTY(EditAnywhere)
	AGhostBossNPC* BossNPC;

	UPROPERTY(EditAnywhere)
	TArray<ASpotLight*> Spotlights;

	UPROPERTY(EditAnywhere)
	TArray<ASandbagActor*> Sandbags;

	UPROPERTY(EditAnywhere)
	APostProcessVolume* PostProcessVolume;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AExponentialHeightFog* FogHeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ABlockingVolume* BlockingVolume;

	UPROPERTY(EditAnywhere)
	float DensityDivider = 600.0f;
};
