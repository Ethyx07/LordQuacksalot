// Fill out your copyright notice in the Description page of Project Settings.


#include "DialogueWidget.h"


/*
  The Dialogue widget used when a player interacts with an actor that has dialogue. Runs the logic for letter by letter dialogue to appear
  and the logic for skipping through each section of dialogue
 */
void UDialogueWidget::UpdateText(FString Dialogue) //Called when interacting with the npc. Begins the dialogue, sets npc name and sets the dialogue line to be looped through
{
	CanvasPanel->SetRenderOpacity(1);
	FText TempNameText = FText::FromString(CurrentNPC->DisplayName + ":");
	NameText->SetText(TempNameText); //Sets name text box to current npc name
	CurrentDialogue = Dialogue; //Stores the current dialogue string to be looped through
	FSlateFontInfo Font = DialogueText->GetFont();
	Font.FontObject = Cast<const UObject>(CurrentNPC->CharacterFont); //Gets the character font to be used as the font style
	DialogueText->SetFont(Font);
	NextChar();
	SetTextStyle(CurrentNPC->DialogueEffects[CurrentNPC->InstanceIndex].TextEffects); //Applies all text effects
}

void UDialogueWidget::HideText() //Hides the widget
{
	CanvasPanel->SetRenderOpacity(0);
}

void UDialogueWidget::NextChar() //Adds the next character in the string text to the displayed dialogue text box. Creating the effect of scrolling text
{
	FText OutputString = FText::FromString(CurrentDialogue.Left(CharIndex + 1));
	DialogueText->SetText(OutputString);
	CharIndex += 1;
	if(CharIndex <= CurrentDialogue.Len())
	{
		GetWorld()->GetTimerManager().SetTimer(NextTextIndexTimer, this, &UDialogueWidget::NextChar, TextSpeed, false); //Updates text based on a variable rate. Allows for settings of slow and fast dialogue speed
	}
	else
	{
		bLineFinished = true; //Once the line is finished it stops and no longer loops
		CharIndex = 0; //Resets char index to 0 for next line
	}
	
}

void UDialogueWidget::NextState()
{
	
	if(bLineFinished) //Makes sure that if the line is finished the next state is either next line of dialogue or closing the dialogue
	{
		
		if(!CurrentNPC->bWaiting) //Prevents any changes whilst current npc is doing an animation/action that the dialogue would interrupt
		{
			CurrentNPC->InstanceIndex += 1;
			CurrentNPC->NextLineIndex();
			CurrentNPC->bTalking = true;
			if(CurrentNPC->InstanceIndex > CurrentNPC->DialogueList.Num() - 1) //Instance index should be max the same index as the last string in the DialogueList array
				{
				HideText(); //Resets everything, hiding text and ends the npc's dialogue
				CurrentNPC->EndDialogue();
				bLineFinished = false;
				CharIndex = 0;
			
				}
			else
			{
				SetTextStyle(CurrentNPC->DialogueEffects[CurrentNPC->InstanceIndex].TextEffects); //Takes in array of text effects for each line of dialogue
				CurrentDialogue = CurrentNPC->DialogueList[CurrentNPC->InstanceIndex]; //If line has finished and theres still more dialogue to go
				CharIndex = 0;
				bLineFinished = false;
				NextChar();
			}
		}
		
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(NextTextIndexTimer); 
		DialogueText->SetText(FText::FromString(CurrentDialogue)); //If line hasnt finished it instantly finishes it
		bLineFinished = true;
	}
}

void UDialogueWidget::SetTextStyle(TArray<TextEffects> Effects)
{
	FSlateFontInfo FontInfo = DialogueText->GetFont(); //Gets the font for the npc
	StopShake(); //Stops the shaking animation as the same text box is used/animated
	for(TextEffects Effect : Effects) //Loops through array of effects allowing for multiple effects to be applied (as long as they dont override one another)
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
	DialogueText->SetFont(FontInfo); //Sets font after applying all effects
}
