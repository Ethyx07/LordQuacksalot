// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperPlayerWidget.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "PlayerDataWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UPlayerDataWidget : public UPaperPlayerWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* PlayerHealth;
	
	float PlayerMaxHealth;

	void SetHealth(float MaxHealth);
	
	void UpdateHealth(float CurrentHealth);

	//UML
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UImage*> AmmoCount;

	void UpdateAmmo(int Index);

	void ReloadAmmo();
	void ClearAmmo();
	
	
};
