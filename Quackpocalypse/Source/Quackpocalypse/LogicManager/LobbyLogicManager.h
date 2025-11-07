// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LevelStateEnum.h"
#include "WorldLogicManager.h"
#include "Quackpocalypse/Interactables/Portal.h"
#include "Quackpocalypse/Interactables/Trophy.h"
#include "Quackpocalypse/NPCs/DirectorNPC.h"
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
	
	bool CheckLevelCompletion();
	void UnlockBossLevel();
	void StartHintTimer(ELevelState Stage, int Count);
	void ActivateBossHint(ELevelState Stage, int Count);

	UPROPERTY(EditAnywhere)
	ACameraActor* MainCamera;
	
	APaperPlayer* Player;

	UPROPERTY(EditAnywhere)
	ADirectorNPC* DirectorNPC;


	FTimerHandle NPCHintTimer;

	UPROPERTY(EditAnywhere)
	APortal* BossPortal;

	
	

	
};
