// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "Quackpocalypse/NPCs/NPC.h"
#include "DialogueWidget.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UDialogueWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	void UpdateText(FString Dialogue);
	void HideText();
	void NextChar();
	void NextState();

	FString CurrentDialogue;
	int CharIndex = 0;

	FTimerHandle NextTextIndexTimer;
	FTimerHandle HideTextTimer;
	
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* CanvasPanel;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DialogueText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* NameText;

	UPROPERTY(EditAnywhere)
	float TextSpeed = 0.01f;

	bool bLineFinished = false;

	ANPC* CurrentNPC;
	
};
