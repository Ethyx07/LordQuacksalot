// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Quackpocalypse/Projectiles/BulletProjectile.h"
#include "Quackpocalypse/Widgets/CrosshairWidget.h"
#include "Quackpocalypse/Interfaces/Damageable.h"
#include "PaperPlayer.h"
#include "Engine/TriggerBox.h"
#include "Blueprint/UserWidget.h"
#include "Animation/WidgetAnimation.h"
#include "Quackpocalypse/Widgets/PlayerDataWidget.h"
#include "WesternPlayer.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API AWesternPlayer : public APaperPlayer, public IDamageable
{
	GENERATED_BODY()

public:
	AWesternPlayer();

	UFUNCTION(BlueprintImplementableEvent)
	void PlayShootAudio();
	
	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbookComponent* GunFlipbook;

	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbook* ReloadFlipbook;

	UPROPERTY(EditAnywhere, Category = "WeaponAttachment")
	UPaperFlipbook* DefaultGunFlipbook;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ShootAction;

	UPROPERTY()
	UCrosshairWidget* CrosshairWidget;
	UPlayerDataWidget* PlayerDataWidget;

	UPROPERTY(EditAnywhere, Category = "Crosshair")
	TSubclassOf<UCrosshairWidget> CrosshairClass;

	UPROPERTY(EditAnywhere, Category = "Projectile")
	TSubclassOf<ABulletProjectile> BulletClass;

	UPROPERTY(EditAnywhere, Category = "PlayerUI")
	TSubclassOf<UPlayerDataWidget> PlayerDataClass;

	UPROPERTY(EditAnywhere)
	int PlayerHealth;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) override;

	
	
	void Shoot();
	void SpawnBullet(FVector HitLocation);

	FVector HitTarget(FVector StartLocation, FVector EndLocation);
	
	FVector CurrentHitLocation;
	
	int CurrentKills = 0;
	bool bCanFire = true;

	//Not in UML
	UPROPERTY(EditAnywhere)
	int MaxBulletCount;

	int CurrentBulletCount = MaxBulletCount;

	void Reload();
	void FinishReload();
	virtual void Interact() override;
	virtual void DialogueFinished() override;
	virtual void DialogueStarted() override;

	FTimerHandle ReloadTimer;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ReloadAction;

	void CheckInteractOverlap() override;
	void SetPauseMenu() override;

	UPROPERTY(EditAnywhere, Category = "SFX")
	UFMODEvent* ReloadAudio;

		
	void MoveDepth(const FInputActionValue& Value) override;
	void MoveVert(const FInputActionValue& Value) override;

	bool bCrosshairReturned = false;

	bool bInFinalArea = false;
	
};


