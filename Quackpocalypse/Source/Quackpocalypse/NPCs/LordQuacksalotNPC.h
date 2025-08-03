// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPC.h"
#include "LordQuacksalotNPC.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ALordQuacksalotNPC : public ANPC
{
	GENERATED_BODY()

	//void Interact_Implementation(AActor* Interactor) override;
	void NextLineIndex() override;
	void EndDialogue() override;
	
	void Transformation();
	void TransformComplete();
public:
	void Despawn();
	virtual void SelectDialogue() override;
	FTimerHandle TransformTimer;
	bool bTransformed = false;

	
	
};
