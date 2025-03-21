// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "CrosshairWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UCrosshairWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable)
	void PlayReloadAnimation();

	UFUNCTION(BlueprintCallable)
	void ReloadComplete();

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* ReloadAnimation;

	UPROPERTY(meta = (BindWidget))
	UImage* CrosshairImage;

	UPROPERTY(meta = (BindWidget))
	UImage* ReloadImage;

	APawn* Owner;

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
