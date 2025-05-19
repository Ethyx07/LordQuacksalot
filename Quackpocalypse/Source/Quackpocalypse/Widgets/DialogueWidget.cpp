// Fill out your copyright notice in the Description page of Project Settings.


#include "DialogueWidget.h"

void UDialogueWidget::UpdateText(FString Dialogue)
{
	CanvasPanel->SetRenderOpacity(1);
	FText TempText = FText::FromString(CurrentNPC->DisplayName + ":");
	NameText->SetText(TempText);
	CurrentDialogue = Dialogue;
	FSlateFontInfo Font = DialogueText->GetFont();
	Font.FontObject = Cast<const UObject>(CurrentNPC->CharacterFont);
	DialogueText->SetFont(Font);
	NextChar();
	SetTextStyle(CurrentNPC->DialogueEffects[CurrentNPC->InstanceIndex].TextEffects);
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
		
		if(!CurrentNPC->bWaiting)
		{
			CurrentNPC->InstanceIndex += 1;
			CurrentNPC->NextLineIndex();
			CurrentNPC->bTalking = true;
			if(CurrentNPC->InstanceIndex > CurrentNPC->DialogueList.Num() - 1) //If dialogue has finished
				{
				HideText();
				CurrentNPC->EndDialogue();
				bLineFinished = false;
				CharIndex = 0;
			
				}
			else
			{
				SetTextStyle(CurrentNPC->DialogueEffects[CurrentNPC->InstanceIndex].TextEffects);
				CurrentDialogue = CurrentNPC->DialogueList[CurrentNPC->InstanceIndex]; //If line has finished and theres still more dialogue to go
				CharIndex = 0;
				bLineFinished = false;
				NextChar();
			}
		}
		
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(NextTextIndexTimer); //If line hasnt finished it instantly finishes it
		DialogueText->SetText(FText::FromString(CurrentDialogue));
		bLineFinished = true;
	}
}

void UDialogueWidget::SetTextStyle(TArray<TextEffects> Effects)
{
	FSlateFontInfo FontInfo = DialogueText->GetFont();
	StopShake();
	for(TextEffects Effect : Effects)
	{
		switch(Effect)
		{
		case TextEffects::SHAKE:
			PlayShake();
			break;
		case TextEffects::NORMAL:
			FontInfo.Size = TextSize;
			break;
		case TextEffects::BIG:
			FontInfo.Size = BigTextSize;
			break;
		case TextEffects::SMALL:
			FontInfo.Size = SmallTextSize;
			break;
		default: break;
		}
	}
	DialogueText->SetFont(FontInfo);
}
