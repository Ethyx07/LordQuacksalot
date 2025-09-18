// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WesternPlayer.h"
#include "BossPlayer.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ABossPlayer : public AWesternPlayer
{
	GENERATED_BODY()
public:
	virtual void Interact() override;
	virtual void DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) override;
};
