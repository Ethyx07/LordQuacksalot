// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerDataWidget.h"

#include "Components/ProgressBar.h"
/*
 * The widget used primarily for the West Paper Player. Future refactoring may have this take over as all player ui
 */
void UPlayerDataWidget::SetHealth(float MaxHealth)
{
	PlayerMaxHealth = MaxHealth;
	PlayerHealth->SetPercent(1); //Sets player health as 1 as the set percent is between 0-1
}

void UPlayerDataWidget::UpdateHealth(float CurrentHealth)
{
	PlayerHealth->SetPercent(CurrentHealth/PlayerMaxHealth);
	if(CurrentHealth/PlayerMaxHealth <= 0.5) //Updates the colour for the health bar, changing it to yellow or red dependant on the percent remaining
	{
		if(CurrentHealth/PlayerMaxHealth <= 0.3)
		{
			PlayerHealth->SetFillColorAndOpacity(FLinearColor::Red);
		}
		else
		{
			PlayerHealth->SetFillColorAndOpacity(FLinearColor::Yellow);
		}
	}
}

void UPlayerDataWidget::UpdateAmmo(int Index) //Takes in an index (bullet number) and sets its render to 0, hiding that bullet image so it shows as empty
{
	AmmoCount[Index]->SetRenderOpacity(0);
}

void UPlayerDataWidget::ReloadAmmo() //Sets all bullet images opacity to 1. Using an array so we could extend on the mag capacity later on
{
	for(UImage* Image : AmmoCount)
	{
		Image->SetRenderOpacity(1);
	}
}

void UPlayerDataWidget::ClearAmmo() //Called when reload is begun as bullets can no longer be fired whilst this cooldown occurs
{
	for(UImage* Image : AmmoCount)
	{
		Image->SetRenderOpacity(0);
	}
}
