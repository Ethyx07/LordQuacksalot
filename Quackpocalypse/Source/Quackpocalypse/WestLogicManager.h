// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WesternPlayer.h"
#include "WorldLogicManager.h"
#include "Engine/TriggerBox.h"
#include "Camera/CameraActor.h"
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
	ATriggerBox* AreaBounds;
	
};

UCLASS()
class QUACKPOCALYPSE_API AWestLogicManager : public AWorldLogicManager
{

	GENERATED_BODY()

	virtual void OnLevelStart() override;
	virtual void CheckWinCondition() override;
	virtual void OnLevelEnd() override;

	UPROPERTY(EditAnywhere, Category = "LevelStart")
	APlayerStart* PlayerStart;
	
	UPROPERTY(EditAnywhere)
	TArray<FareaStruct> AreaData;

	int CurrentAreaIndex = 0;

	ATriggerBox* CurrentBounds;
	int CurrentGoal;
	ACameraActor* CurrentCamera;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AWesternPlayer> WesternPlayerClass;
	
	AWesternPlayer* LevelPlayer;
	
	
};
