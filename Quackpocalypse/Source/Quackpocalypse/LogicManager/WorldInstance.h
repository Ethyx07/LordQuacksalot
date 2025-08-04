// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WorldLogicManager.h"
#include "WorldInstance.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UWorldInstance : public UGameInstance
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere)
	TMap<FString, TSubclassOf<AWorldLogicManager>> WorldLogicManagers;
	

	UPROPERTY()
	AWorldLogicManager* CurrentWorldLogic;

	FString CurrentKey;

public:
	virtual void Init() override;

	UFUNCTION(BlueprintCallable)
	void SetCurrentWorldLogic(FString LevelKey, bool bReturningToLobby);
	void OnLevelLoaded(FString LevelKey, bool bReturningToLobby);

	UPROPERTY(EditAnywhere)
	TMap<FString, bool> CompletedLevels;

	UFUNCTION(BlueprintCallable)
	AWorldLogicManager* GetCurrentLogic();

	UFUNCTION(BlueprintCallable)
	void UpdateRotationValue(float RotationValue);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RotationMultiplier = 5.0f;
	
	
};
