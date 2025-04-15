// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "PossessionWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UPossessionWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* PossessionProgress;

	void UpdateProgress(float PossessionVal);
};
