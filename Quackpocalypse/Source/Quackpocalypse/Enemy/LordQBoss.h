// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/Character.h"
#include "Quackpocalypse/Components/TentacleComponent.h"
#include "Quackpocalypse/Environmental/AttackPoint.h"
#include "Quackpocalypse/Environmental/ConveyerBelt.h"
#include "Quackpocalypse/Environmental/PlatformActor.h"
#include "Quackpocalypse/Environmental/Rubble.h"
#include "Quackpocalypse/Interfaces/Damageable.h"
#include "Quackpocalypse/Player/BossPlayer.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Widgets/BossBarWidget.h"
#include "LordQBoss.generated.h"



USTRUCT(BlueprintType)
struct FPlatformTentaclePair
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boss|Tentacles")
	APlatformActor* Platform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boss|Tentacles")
	UTentacleComponent* Tentacle;
};

UCLASS()
class QUACKPOCALYPSE_API ALordQBoss : public ACharacter, public IDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALordQBoss();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void SelectTarget();
	
	//void UpdateHealth();
	UFUNCTION(BlueprintCallable)
	void ClearStageTwo();
	UFUNCTION(BlueprintCallable)
	void ResetHealth();
	void BeginDeath();
	void Die();
	void AttackWarning();
	void ResetAnimation();
	void ResetDamageAnimation();
	UPROPERTY(EditAnywhere)
	TArray<FPlatformTentaclePair> TentacleTargets;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBossBarWidget> BossWidgetClass;

	UPROPERTY(BlueprintReadWrite)
	UBossBarWidget* BossUI;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* FlipbookComponent;
	
	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleOne;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleTwo;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleThree;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleFour;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleFive;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleSix;

	FTimerHandle TargetTimer;
	FTimerHandle AttackTimer;
	FTimerHandle HealthCheckTimer;
	FTimerHandle HealthRefillTimer;
	FTimerHandle RubbleDamageTimer;
	FTimerHandle VulnerabilityTimer;
	FTimerHandle AnimationTimer;
	FTimerHandle DamageAnimationTimer;
	FTimerHandle DieTimer;

	APlatformActor* TargetPlatform;
	
	ABossPlayer* Player;

	UPROPERTY(EditAnywhere)
	int MaxHealth = 5;

	UPROPERTY(EditAnywhere)
	TArray<FColor> ColourStates;
	
	TArray<UTentacleComponent*> Tentacles;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> CameraShake;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCameraShakeBase> RubbleHit;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* AttackWarningFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* DefaultFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* DefaultFlailFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* Stage1DamageFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* Stage3DamageFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* DeathFlipbook;

	TArray<AAttackPoint*> TargetPoints;

	int StageIndex = 0;

	int CurrentHealth;
	bool bDamageable = false;
	bool bDying = false;

	UPROPERTY(EditAnywhere)
	float TargetTime = 7.5f;
	
	UPROPERTY(EditAnywhere)
	float AttackTime = 3.0f;

	UPROPERTY(EditAnywhere)
	float CooldownTime = 5.0f;

	UPROPERTY(EditAnywhere)
	AConveyerBelt* ConveyerBelt;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ARubble> RubbleClass;

	UPROPERTY(EditAnywhere)
	int RubbleSpawnAmount = 3;

	UPROPERTY(EditAnywhere)
	float RubbleHeightOffset = 200.0f;
	
	virtual void DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) override;
	void TriggerTentacle(UTentacleComponent* Tentacle, APlatformActor* Platform);
	bool UpdateTentacleStatus(APlatformActor* Platform);
	void CheckTentacles();
	void UpdateLogic();
	void ThrowProjectile();
	void StartDamageTimer();
	void SpawnDamageRubble();
	void SearchForPlayer();
	void ResetVulnerability();
	void ClearTimers();
	
};




