// Fill out your copyright notice in the Description page of Project Settings.


#include "DialogueWidget.h"

void UDialogueWidget::UpdateText(FString Dialogue)
{
	DialogueText->SetOpacity(1);
	CurrentDialogue = Dialogue;
	NextChar();
	//GetWorld()->GetTimerManager().SetTimer(HideTextTimer, 5, false);
}

void UDialogueWidget::HideText()
{
	DialogueText->SetOpacity(0);
}

void UDialogueWidget::NextChar()
{
	FText OutputString = FText::FromString(CurrentDialogue.Left(CharIndex + 1));
	DialogueText->SetText(OutputString);
	CharIndex += 1;
	if(CharIndex <= CurrentDialogue.Len())
	{
		GetWorld()->GetTimerManager().SetTimer(NextTextIndexTimer, this, &UDialogueWidget::NextChar, TextSpeed, false);
	}
	else
	{
		CharIndex = 0;
	}
	
}
