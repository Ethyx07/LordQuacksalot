// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "DialogueWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UDialogueWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	void UpdateText(FText Dialogue);
	void HideText();

	FTimerHandle HideTextTimer;
	

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DialogueText;
	
	
};
