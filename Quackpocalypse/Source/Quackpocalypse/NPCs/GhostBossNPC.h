// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPC.h"
#include "Quackpocalypse/Player/StealthPlayer.h"
#include "Quackpocalypse/Interactables/Trophy.h"
#include "GhostBossNPC.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AGhostBossNPC : public ANPC
{
	GENERATED_BODY()


	

public:
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual void NextLineIndex() override;

	void ResetAnimation();
	void Despawn();
	void SpawnTrophy();
	bool bDialogueActive = false;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATrophy> TrophyClass;
	
	AStealthPlayer* MainPlayer;

	FTimerHandle AnimationTimer;
};
