// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FMODBlueprintStatics.h"
#include "Quackpocalypse/Enemy/CowboyDuck.h"
#include "FMODEvent.h"
#include "NavigationSystem.h"
#include "Quackpocalypse/Enemy/Spawner.h"
#include "Quackpocalypse/Player/WesternPlayer.h"
#include "WorldLogicManager.h"
#include "Engine/TriggerBox.h"
#include "Camera/CameraActor.h"
#include "Engine/BlockingVolume.h"
#include "Engine/SpotLight.h"
#include "WestLogicManager.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FareaStruct
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	ACameraActor* AreaCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	int TargetGoal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	ABlockingVolume* AreaBounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	AActor* SpawnLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	ATriggerBox* ExitBox;
	
};

USTRUCT(BlueprintType)
struct FEnemySpawns
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemySpawn")
	TArray<ASpawner*> SpawnLocations;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "EnemySpawn")
	TArray<UNavigationSystemV1*> NavArea;
	
};

UCLASS()
class QUACKPOCALYPSE_API AWestLogicManager : public AWorldLogicManager
{

	GENERATED_BODY()
public:
	
	
	virtual void OnLevelStart() override;
	virtual void CheckWinCondition() override;
	virtual void OnLevelEnd() override;
	void LoadNextSection();
	void LoadFinalSection();
	UFUNCTION()
	void OnExitBoxEntered(AActor* BoxActor, AActor* OverlappedActor);

	UFUNCTION(BlueprintImplementableEvent)
	void EnterFinalArea();

	UFUNCTION(BlueprintImplementableEvent)
	void EnterNextArea(int Index);

	//UFUNCTION(BlueprintImplementableEvent)
	//void PlayQuack();

	//UFUNCTION(BlueprintImplementableEvent)
	//void EndQuack();

	void StartAreaSpawning();
	void StartBossFight();
	

	UPROPERTY(EditAnywhere)
	TArray<FEnemySpawns> EnemySpawnArea;
	
	UPROPERTY(EditAnywhere)
	TArray<FareaStruct> AreaData;

	UPROPERTY(EditAnywhere)
	ASpawner* BossSpawner;

	UPROPERTY(EditAnywhere)
	ASpotLight* NextAreaLight;

	UPROPERTY(EditAnywhere)
	AActor* TrophySpawnLocation;

	UPROPERTY(EditAnywhere)
	ACameraActor* MainCamera;
	
	bool bInitialEncounter = true;
	int CurrentAreaIndex = 0;
	bool bInFinalArea = false;
	
	UPROPERTY(EditAnywhere)
	bool bEnemyCanSpawn = true;

    TArray<ASpawner*> EnemySpawnLocations;
    TArray<UNavigationSystemV1*> EnemyNavAreas;
	ABlockingVolume* CurrentBounds;
	ATriggerBox* CurrentExitBox;
	int CurrentGoal;
	ACameraActor* CurrentCamera;
	
	AWesternPlayer* LevelPlayer;
	
	APlayerController* PlayerController;

	FTimerHandle SpawnTimer;

	//Not in UML
	UFMODAudioComponent* AudioComponent;
	
	
	AWestLogicManager();

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> MainEnemyClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> BillyJrClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> BossClass;

	bool bBestieKilled = false;
};
