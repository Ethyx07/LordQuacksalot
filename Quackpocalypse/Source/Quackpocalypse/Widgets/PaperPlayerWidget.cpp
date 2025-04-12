// Fill out your copyright notice in the Description page of Project Settings.


#include "PaperPlayerWidget.h"

void UPaperPlayerWidget::DisplayInteract()
{
	InteractText->SetOpacity(1);
}

void UPaperPlayerWidget::HideInteract()
{
	InteractText->SetOpacity(0);
}
