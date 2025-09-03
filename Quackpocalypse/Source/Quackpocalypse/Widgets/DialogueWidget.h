// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "TextEffectsEnum.h"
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

	UFUNCTION(BlueprintImplementableEvent)
	void PlayShake();

	UFUNCTION(BlueprintImplementableEvent)
	void StopShake();

	UFUNCTION(BlueprintImplementableEvent)
	void PlayFAnimation();

	void SetTextStyle(TArray<TextEffects> Effects);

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

	UPROPERTY(EditAnywhere)
	float TextSize = 24;

	UPROPERTY(EditAnywhere)
	float SmallTextSize = 12;

	UPROPERTY(EditAnywhere)
	float BigTextSize = 36;

	bool bLineFinished = false;

	ANPC* CurrentNPC;
	
};
