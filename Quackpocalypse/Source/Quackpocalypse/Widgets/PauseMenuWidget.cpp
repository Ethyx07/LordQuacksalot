// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseMenuWidget.h"

#include "Kismet/GameplayStatics.h"

void UPauseMenuWidget::DisplayMenu()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0);
}

void UPauseMenuWidget::HideMenu()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
}

void UPauseMenuWidget::DisplayControls()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0);
}

void UPauseMenuWidget::HideControls()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1);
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
