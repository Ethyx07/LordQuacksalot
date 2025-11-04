// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseMenuWidget.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

/*
 * The User Widget for the game's pause menu. Stores controls and logic for pausing the game
 */
void UPauseMenuWidget::DisplayMenu() //Displays the pause menu and adds their collision/hit test
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0);
	GetWorld()->GetFirstPlayerController()->bShowMouseCursor = true;
	SetMouseInput();
	MenuBox->SetRenderOpacity(1);
	ControlsMenu->SetVisibility(ESlateVisibility::HitTestInvisible);
	PauseMenu->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	PauseMenu->SetRenderOpacity(1);
	bInPauseMenu = true;
}

void UPauseMenuWidget::HideMenu() //Hides the pause menu and remove their collision/hit test
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
	MenuBox->SetRenderOpacity(0);
	PauseMenu->SetRenderOpacity(0);
	PauseMenu->SetVisibility(ESlateVisibility::HitTestInvisible);
	bInPauseMenu = false;
	GetWorld()->GetFirstPlayerController()->bShowMouseCursor = false;
}

void UPauseMenuWidget::DisplayControls() //Displays the controls menu and adds their collision/hit test
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0);
	SetMouseInput();
	MenuBox->SetRenderOpacity(1);
	PauseMenu->SetRenderOpacity(0);
	PauseMenu->SetVisibility(ESlateVisibility::HitTestInvisible);
	ControlsMenu->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	ControlsMenu->SetRenderOpacity(1);
	GetWorld()->GetFirstPlayerController()->bShowMouseCursor = true;
	Guidebook->SetBrushFromTexture(OpenBook, true);
	bInPauseMenu = true;
}

void UPauseMenuWidget::HideControls() //Hides the controls menu and remove their collision/hit test
{
	ControlsMenu->SetRenderOpacity(0);
	ControlsMenu->SetVisibility(ESlateVisibility::HitTestInvisible);
	PauseMenu->SetRenderOpacity(1);
	PauseMenu->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	Guidebook->SetBrushFromTexture(ClosedBook, true);
}

void UPauseMenuWidget::SetControlsDisplay(FString ControlID) //Sets the controls text based on the controlID given
{
	TArray<FString> Controls;
	if(ControlsDT)
	{
		TArray<FControlStruct*> Rows;
		ControlsDT->GetAllRows("Controls Rows", Rows);
		for(FControlStruct* Row : Rows)
		{
			if(Row->ControlID == ControlID) //Finds row with current id and stores the array of controls
			{
				Controls = Row->ControlsList;
			}
		}
	}
	FString ControlText = "";
	for(FString Control : Controls) //Appends/adds all controls to the control text
	{
		ControlText = ControlText.Append(Control + "\n");
	}
	ControlsText->SetText(FText::FromString(ControlText));
}

void UPauseMenuWidget::SetSensitivityBar(float Sens)
{
	SensitivitySlider->SetValue(Sens);
	SensText->SetText(FText::AsNumber(Sens));
}

void UPauseMenuWidget::ReturnToLobby() //Allows players to return to lobby anytime in a stage
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	HideMenu();
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(GetWorld()->GetGameInstance());
	AWorldLogicManager* LogicManager = WorldInstance->GetCurrentLogic();
	LogicManager->OnLevelEnd();
	WorldInstance->SetCurrentWorldLogic("Lobby", true);
}


