// Fill out your copyright notice in the Description page of Project Settings.


#include "PossessionWidget.h"

void UPossessionWidget::UpdateProgress(float PossessionVal)
{
	PossessionProgress->SetPercent(PossessionVal);
}
