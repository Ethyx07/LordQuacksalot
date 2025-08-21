// Fill out your copyright notice in the Description page of Project Settings.


#include "PaperPlayerWidget.h"
/*
 * Basic widget used for all players. Stores the interact text to remind players on what to press to interact with actors
 */
void UPaperPlayerWidget::DisplayInteract()
{
	InteractText->SetOpacity(1);
}

void UPaperPlayerWidget::HideInteract()
{
	InteractText->SetOpacity(0);
}
