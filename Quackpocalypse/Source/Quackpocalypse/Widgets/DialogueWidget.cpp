// Fill out your copyright notice in the Description page of Project Settings.


#include "DialogueWidget.h"

void UDialogueWidget::UpdateText(FString Dialogue)
{
	CanvasPanel->SetRenderOpacity(1);
	FText TempText = FText::FromString(CurrentNPC->DisplayName + ":");
	NameText->SetText(TempText);
	CurrentDialogue = Dialogue;
	NextChar();
	//GetWorld()->GetTimerManager().SetTimer(HideTextTimer, 5, false);
}

void UDialogueWidget::HideText()
{
	CanvasPanel->SetRenderOpacity(0);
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
		bLineFinished = true;
		CharIndex = 0;
	}
	
}

void UDialogueWidget::NextState()
{
	if(bLineFinished)
	{
		CurrentNPC->InstanceIndex += 1;
		CurrentNPC->NextLineIndex();
		CurrentNPC->bTalking = true;
		if(CurrentNPC->InstanceIndex > CurrentNPC->DialogueList.Num() - 1)
		{
			HideText();
			CurrentNPC->EndDialogue();
			bLineFinished = false;
			CharIndex = 0;
			
		}
		else
		{
			CurrentDialogue = CurrentNPC->DialogueList[CurrentNPC->InstanceIndex];
			CharIndex = 0;
			bLineFinished = false;
			NextChar();
		}
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(NextTextIndexTimer);
		DialogueText->SetText(FText::FromString(CurrentDialogue));
		bLineFinished = true;
	}
}
