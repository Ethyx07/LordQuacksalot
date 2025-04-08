// Fill out your copyright notice in the Description page of Project Settings.


#include "BossBarWidget.h"


void UBossBarWidget::SetupUI(FString BossText, float MaxHP)
{
	BossName->SetText(FText::FromString(BossText));
	MaxHealth = MaxHP;
}

void UBossBarWidget::UpdateUI(float CurrentHealth)
{
	HealthBar->SetPercent((CurrentHealth/MaxHealth));
}

void UBossBarWidget::DeleteUI()
{
	RemoveFromParent();
}
