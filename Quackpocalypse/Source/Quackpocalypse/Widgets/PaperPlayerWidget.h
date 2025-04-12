// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "PaperPlayerWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UPaperPlayerWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* InteractText;

	void DisplayInteract();
	void HideInteract();
	
	
};
