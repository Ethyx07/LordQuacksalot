// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "GameFramework/PlayerStart.h"
#include "WorldLogicManager.generated.h"
class ALever;
UCLASS(Abstract)
class QUACKPOCALYPSE_API AWorldLogicManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWorldLogicManager();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void OnLevelStart();

	UFUNCTION(BlueprintCallable)
	virtual void CheckWinCondition();
	UFUNCTION(BlueprintCallable)
	virtual void OnLevelEnd();
	virtual void LeverPulled(ALever* LeverPulled);
	
	UPROPERTY(EditAnywhere, Category = "SpawnInfo")
	TSubclassOf<APaperPlayer> PlayerClass;

	UPROPERTY(EditAnywhere, Category = "SpawnInfo")
	APlayerStart* PlayerStart;
};
