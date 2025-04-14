// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WorldLogicManager.h"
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


	AStealthPlayer* LevelPlayer;
	APlayerController* PlayerController;

	UPROPERTY(EditAnywhere)
	ACameraActor* MainCamera;
};
