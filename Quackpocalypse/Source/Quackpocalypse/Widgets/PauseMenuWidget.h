// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/HorizontalBox.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/Slider.h"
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

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UHorizontalBox* ControlsMenu;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UHorizontalBox* PauseMenu;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UHorizontalBox* MenuBox;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UImage* Guidebook;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	UOverlay* ControlIcon;
	
	
	UPROPERTY(EditAnywhere)
	UDataTable* ControlsDT;


	UPROPERTY(EditAnywhere)
	UTexture2D* OpenBook;

	UPROPERTY(EditAnywhere)
	UTexture2D* ClosedBook;
	
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* SensText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (BindWidget))
	USlider* SensitivitySlider;
	
	void DisplayMenu();

	UFUNCTION(BlueprintCallable)
	void HideMenu();
	UFUNCTION(BlueprintCallable)
	void DisplayControls();
	UFUNCTION(BlueprintCallable)
	void HideControls();

	UFUNCTION(BlueprintImplementableEvent)
	void SetMouseInput();
	void SetControlsDisplay(FString ControlID);

	void SetSensitivityBar(float Sens);

	UFUNCTION(BlueprintCallable)
	void ReturnToLobby();

	bool bInPauseMenu = false;

};
