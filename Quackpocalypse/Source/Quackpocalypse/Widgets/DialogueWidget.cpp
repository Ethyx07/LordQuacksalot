// Fill out your copyright notice in the Description page of Project Settings.


#include "DialogueWidget.h"

void UDialogueWidget::UpdateText(FText Dialogue)
{
	DialogueText->SetOpacity(1);
	DialogueText->SetText(Dialogue);
	GetWorld()->GetTimerManager().SetTimer(HideTextTimer, 5, false);
}

void UDialogueWidget::HideText()
{
	DialogueText->SetOpacity(0);
}
