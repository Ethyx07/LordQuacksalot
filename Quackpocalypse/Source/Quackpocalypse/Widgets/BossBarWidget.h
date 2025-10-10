// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "BossBarWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UBossBarWidget : public UUserWidget
{
	GENERATED_BODY()
	

	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;

	

public:
	float MaxHealth;

	void SetupUI(float MaxHP);
	void UpdateUI(float CurrentHealth);
	void DeleteUI();
	void UpdateUIColour(FLinearColor NewColour);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void PlayHealAnimation();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void PlayLoseHealthAnimation();

	
	
};
