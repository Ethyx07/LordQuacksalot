// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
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

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* Canvas;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WiggleUI;

	void ShowPossession();
	void HidePossession();
	
	void UpdateProgress(float PossessionVal);
	void UpdateWiggleText(bool bLeftPressed);
};
