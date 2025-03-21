// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperPlayer.h"
#include "Engine/TriggerBox.h"
#include "Blueprint/UserWidget.h"
#include "Animation/WidgetAnimation.h"
#include "WesternPlayer.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AWesternPlayer : public APaperPlayer
{
	GENERATED_BODY()

public:
	AWesternPlayer();
	
	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbookComponent* GunFlipbook;

	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbook* ReloadFlipbook;

	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbook* DefaultGunFlipbook;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ShootAction;

	UPROPERTY(EditAnywhere, Category = "Crosshair")
	UUserWidget* CrosshairWidget;

	UPROPERTY(EditAnywhere, Category = "Crosshair")
	TSubclassOf<UUserWidget> CrosshairClass;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	void SetAreaBounds(ATriggerBox* Bounds);
	void Shoot();

	AActor* HitTarget(FVector StartLocation, FVector EndLocation);
	

	ATriggerBox* CurrentBounds;
	
	float yMinBounds;
	float yMaxBounds;
	int CurrentKills = 0;
	bool bCanFire = true;
};


