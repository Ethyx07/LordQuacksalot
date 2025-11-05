// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"
#include "TentacleComponent.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UTentacleComponent : public UPaperFlipbookComponent
{
	GENERATED_BODY()

public:
	UTentacleComponent();
	virtual void BeginPlay() override;
	
	
	void Attack();
	void ResetPosition();
	void SetTrapped();
	void SetCooldownAnimation();
	void SetDefaultAnimation();

	UPROPERTY(EditAnywhere)
	bool bIsTrapped = false;
	bool bOnCooldown = false;

	float CooldownTime = 5.0f;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* DefaultFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* AttackFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* CooldownFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* RetractFlipbook;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* MaterialInterface;

	UMaterialInstanceDynamic* TentacleMaterial;
	FTimerHandle CooldownTimer;
	FTimerHandle AnimationTimer;
};
