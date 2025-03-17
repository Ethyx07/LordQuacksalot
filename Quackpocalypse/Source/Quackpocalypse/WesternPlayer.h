// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperPlayer.h"
#include "Engine/TriggerBox.h"
#include "WesternPlayer.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AWesternPlayer : public APaperPlayer
{
	GENERATED_BODY()

public:

	
	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbookComponent* GunFlipbook;

	virtual void Tick(float DeltaSeconds) override;
	
	void SetAreaBounds(ATriggerBox* Bounds);

	ATriggerBox* CurrentBounds;
	
	float yMinBounds;
	float yMaxBounds;
};
