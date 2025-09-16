// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPC.h"
#include "Quackpocalypse/Player/StealthPlayer.h"
#include "Quackpocalypse/Interactables/Trophy.h"
#include "Quackpocalypse/Widgets/BossBarWidget.h"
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
	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;

	void ResetAnimation();
	void Despawn();
	void SpawnTrophy();
	void AddUIToViewport();
	bool bDialogueActive = false;
	bool bInCinematic = false;
	bool bLastLine = false;
	bool bDying = false;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATrophy> TrophyClass;
	
	AStealthPlayer* MainPlayer;

	FRotator StartingRotation;

	FTimerHandle AnimationTimer;
	FTimerHandle UISpawnTimer;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBossBarWidget> BossWidgetClass;

	UBossBarWidget* BossUI;

	int BossHealth = 5;
};
