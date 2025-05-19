// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NavigationSystem.h"
#include "PaperFlipbookComponent.h"
#include "Spawner.h"
#include "FMODEvent.h"
#include "Quackpocalypse/Widgets/BossBarWidget.h"
#include "Quackpocalypse/Interactables/Trophy.h"
#include "GameFramework/Character.h"
#include "Quackpocalypse/Interfaces/Damageable.h"
#include "CowboyDuck.generated.h"

UCLASS()
class QUACKPOCALYPSE_API ACowboyDuck : public ACharacter, public IDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACowboyDuck();
	void Flee();

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* EnemyFlipbook;

	UPROPERTY(EditAnywhere, Category = "Animation")
	UPaperFlipbook* DieFlipbook;

	UPROPERTY(EditAnywhere, Category = "Stats")
	int EnemyHealth = 1;
	

	FTimerHandle ActionTimer;
	ASpawner* Spawner;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATrophy> TrophyClass;

	UPROPERTY(EditAnywhere)
	FString BossName;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBossBarWidget> BossWidgetClass;

	UBossBarWidget* BossUI;
		
	FVector TrophySpawnLocation;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) override;
	virtual void EnemyDespawn();
	void SetNavigationRegion(UNavigationSystemV1* NavigationSystem);
	void UpdateFlipbook(UPaperFlipbook* Flipbook);
	
	//Not in UML
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UFMODEvent*> QuackArray;

	UPROPERTY(EditAnywhere)
	UFMODEvent* QuackEvent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bClearFootsteps = false;
	
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void PlayAudio(UFMODEvent* Event);
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void StopAudio();
};
