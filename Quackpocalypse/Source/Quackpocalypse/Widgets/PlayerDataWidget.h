// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperPlayerWidget.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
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
	UTextBlock* PlayerHealth;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* PlayerMaxHealth;

	void SetHealth(int MaxHealth);
	
	void UpdateHealth(int CurrentHealth);

	//UML
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UImage*> AmmoCount;

	void UpdateAmmo(int Index);

	void ReloadAmmo();
	
	
};
