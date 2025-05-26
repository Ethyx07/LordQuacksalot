// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseMenuWidget.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

void UPauseMenuWidget::DisplayMenu()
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

void UPauseMenuWidget::HideMenu()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
	MenuBox->SetRenderOpacity(0);
	PauseMenu->SetRenderOpacity(0);
	PauseMenu->SetVisibility(ESlateVisibility::HitTestInvisible);
	bInPauseMenu = false;
	GetWorld()->GetFirstPlayerController()->bShowMouseCursor = false;
}

void UPauseMenuWidget::DisplayControls()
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

void UPauseMenuWidget::HideControls()
{
	//UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
	ControlsMenu->SetRenderOpacity(0);
	ControlsMenu->SetVisibility(ESlateVisibility::HitTestInvisible);
	PauseMenu->SetRenderOpacity(1);
	PauseMenu->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	Guidebook->SetBrushFromTexture(ClosedBook, true);
	bInPauseMenu = false;
}

void UPauseMenuWidget::SetControlsDisplay(FString ControlID)
{
	TArray<FString> Controls;
	if(ControlsDT)
	{
		TArray<FControlStruct*> Rows;
		ControlsDT->GetAllRows("Controls Rows", Rows);
		for(FControlStruct* Row : Rows)
		{
			if(Row->ControlID == ControlID)
			{
				Controls = Row->ControlsList;
			}
		}
	}
	FString ControlText = "";
	for(FString Control : Controls)
	{
		ControlText = ControlText.Append(Control + "\n");
	}
	ControlsText->SetText(FText::FromString(ControlText));
}


