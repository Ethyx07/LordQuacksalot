// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WorldLogicManager.h"
#include "LobbyLogicManager.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ALobbyLogicManager : public AWorldLogicManager
{
	GENERATED_BODY()

public:
	
	virtual void OnLevelStart() override;
	virtual void CheckWinCondition() override;
	virtual void OnLevelEnd() override;

	virtual void OnLevelReturn();

	APaperPlayer* Player;

	bool CheckLevelCompletion();

	void UnlockBossLevel();
};
