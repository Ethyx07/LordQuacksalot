// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "PauseMenuWidget.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FControlStruct : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	FString ControlID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FString> ControlsList;
	
};

UCLASS()
class QUACKPOCALYPSE_API UPauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UTextBlock* ControlsText;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UCanvasPanel* CanvasPanel;

	UPROPERTY(EditAnywhere)
	UDataTable* ControlsDT;
public:
	
	void DisplayMenu();
	void HideMenu();
	void DisplayControls();
	void HideControls();

	void SetControlsDisplay(FString ControlID);
	
};
