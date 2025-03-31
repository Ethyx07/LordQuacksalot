// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WesternPlayer.h"
#include "WorldLogicManager.h"
#include "Engine/TriggerBox.h"
#include "Camera/CameraActor.h"
#include "Engine/SpotLight.h"
#include "WestLogicManager.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FareaStruct
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	ACameraActor* AreaCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	int TargetGoal;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	ATriggerBox* AreaBounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AreaData")
	ATriggerBox* ExitBox;
	
};

UCLASS()
class QUACKPOCALYPSE_API AWestLogicManager : public AWorldLogicManager
{

	GENERATED_BODY()
public:
	virtual void OnLevelStart() override;
	virtual void CheckWinCondition() override;
	virtual void OnLevelEnd() override;
	void LoadNextSection();
	void LoadFinalSection();
	UFUNCTION()
	void OnExitBoxEntered(AActor* BoxActor, AActor* OverlappedActor);

	FVector GetCurrentCameraPos();

	
	
	UPROPERTY(EditAnywhere)
	TArray<FareaStruct> AreaData;

	UPROPERTY(EditAnywhere)
	ASpotLight* NextAreaLight;

	int CurrentAreaIndex = 0;

	ATriggerBox* CurrentBounds;
	ATriggerBox* CurrentExitBox;
	int CurrentGoal;
	ACameraActor* CurrentCamera;
	
	
	AWesternPlayer* LevelPlayer;
	APlayerController* PlayerController;
	
	
};
