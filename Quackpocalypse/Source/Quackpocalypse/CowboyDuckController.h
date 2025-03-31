// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "CowboyDuckController.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ACowboyDuckController : public AAIController
{
	GENERATED_BODY()

public:
	ACowboyDuckController();

	virtual void BeginPlay() override;
	
	APawn* TargetPlayer;
};
