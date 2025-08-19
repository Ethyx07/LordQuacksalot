// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerDataWidget.h"

#include "Components/ProgressBar.h"

void UPlayerDataWidget::SetHealth(float MaxHealth)
{
	PlayerMaxHealth = MaxHealth;
	PlayerHealth->SetPercent(1);
}

void UPlayerDataWidget::UpdateHealth(float CurrentHealth)
{
	PlayerHealth->SetPercent(CurrentHealth/PlayerMaxHealth);
	if(CurrentHealth/PlayerMaxHealth <= 0.5)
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

void UPlayerDataWidget::UpdateAmmo(int Index)
{
	AmmoCount[Index]->SetRenderOpacity(0);
}

void UPlayerDataWidget::ReloadAmmo()
{
	for(UImage* Image : AmmoCount)
	{
		Image->SetRenderOpacity(1);
	}
}

void UPlayerDataWidget::ClearAmmo()
{
	for(UImage* Image : AmmoCount)
	{
		Image->SetRenderOpacity(0);
	}
}
