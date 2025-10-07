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
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void MoveDepth(const FInputActionValue& Value) override;
	virtual void Look(const FInputActionValue& Value) override;
	
	void PlayerCaught();
	void SneakPressed();
	void SneakReleased();

	UPROPERTY(EditAnywhere)
	UMaterialInterface* MaterialInterface;

	UMaterialInstanceDynamic* CaughtMaterial;

	bool bIsSneaking = false;
	UPROPERTY(EditAnywhere)
	UInputAction* SneakAction;

	float MovementSpeed;
	bool bInStageTwo = false;
};
