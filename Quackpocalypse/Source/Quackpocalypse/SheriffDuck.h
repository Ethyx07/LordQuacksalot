// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BossBarWidget.h"
#include "CowboyDuck.h"
#include "Interactable.h"
#include "Trophy.h"
#include "SheriffDuck.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ASheriffDuck : public ACowboyDuck
{
	GENERATED_BODY()

public:
	ASheriffDuck();
	virtual void BeginPlay() override;
	virtual void DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) override;
	void EnemyDespawn();

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATrophy> TrophyClass;

	UPROPERTY(EditAnywhere)
	FString BossName;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBossBarWidget> BossWidgetClass;

	UBossBarWidget* BossUI;
	
	FVector TrophySpawnLocation;
	
	
};
