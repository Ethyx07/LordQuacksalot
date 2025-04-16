// Fill out your copyright notice in the Description page of Project Settings.


#include "PossessionWidget.h"

void UPossessionWidget::ShowPossession()
{
	Canvas->SetRenderOpacity(1);
}

void UPossessionWidget::HidePossession()
{
	WiggleUI->SetText(FText::FromString("Z or C"));
	Canvas->SetRenderOpacity(0);
}

void UPossessionWidget::UpdateProgress(float PossessionVal)
{
	PossessionProgress->SetPercent(PossessionVal);
}

void UPossessionWidget::UpdateWiggleText(bool bLeftPressed)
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
