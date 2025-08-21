// Fill out your copyright notice in the Description page of Project Settings.


#include "PossessionWidget.h"
/*
 * User widget for the Stealth level. Used only when the player is being possessed
 */
void UPossessionWidget::ShowPossession() //Makes possession widget visible
{
	Canvas->SetRenderOpacity(1);
}

void UPossessionWidget::HidePossession() //Hides possession widget
{
	WiggleUI->SetText(FText::FromString("Z or C")); //Resets the text to its default string
	Canvas->SetRenderOpacity(0);
}

void UPossessionWidget::UpdateProgress(float PossessionVal) //Changes the possession value. Allows for it to be increased or decreased based on other actor logic
{
	PossessionProgress->SetPercent(PossessionVal);
}

void UPossessionWidget::UpdateWiggleText(bool bLeftPressed) //Updates the Z or C which shows player which button needs to be pressed currently
{
	if(bLeftPressed)
	{
		WiggleUI->SetText(FText::FromString("Z -> C"));
	}
	else
	{
		WiggleUI->SetText(FText::FromString("Z <- C"));
	}
}
