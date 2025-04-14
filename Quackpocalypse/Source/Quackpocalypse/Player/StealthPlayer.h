// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperPlayer.h"
#include "StealthPlayer.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AStealthPlayer : public APaperPlayer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	UInputAction* RevealAction;

	void RevealPressed();
	void RevealReleased();
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
