// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPC.h"
#include "Quackpocalypse/LogicManager/WestLogicManager.h"
#include "SheriffNPC.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ASheriffNPC : public ANPC
{
	GENERATED_BODY()

public:
	void NextLineIndex() override;
	void EndDialogue() override;

	UPROPERTY(EditAnywhere)
	FVector MoveToLocation;
	UPROPERTY(EditAnywhere)
	float Speed = 5;

	UPROPERTY(EditAnywhere)
	AWestLogicManager* WestLogicManager;

	bool bMoveToLocation = false;
	bool bEndCry = false;

	void Tick(float DeltaSeconds) override;
};
