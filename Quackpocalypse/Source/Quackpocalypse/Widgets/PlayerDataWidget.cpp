// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerDataWidget.h"

void UPlayerDataWidget::SetHealth(int MaxHealth)
{
	PlayerMaxHealth->SetText(FText::AsNumber(MaxHealth));
	PlayerHealth->SetText(FText::AsNumber(MaxHealth));
}

void UPlayerDataWidget::UpdateHealth(int CurrentHealth)
{
	PlayerHealth->SetText(FText::AsNumber(CurrentHealth));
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
