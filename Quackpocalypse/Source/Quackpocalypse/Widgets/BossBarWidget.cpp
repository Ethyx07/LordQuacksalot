// Fill out your copyright notice in the Description page of Project Settings.


#include "BossBarWidget.h"

/*
 * The UI widget used when entering a boss battle. Adds to the viewport with boss name and constantly updating hp data
 */
void UBossBarWidget::SetupUI(FString BossText, float MaxHP)
{
	BossName->SetText(FText::FromString(BossText)); //Sets text based on the boss that spawns it using their name
	MaxHealth = MaxHP; //Sets current progression bar hp value to its max value
}

void UBossBarWidget::UpdateUI(float CurrentHealth)
{
	HealthBar->SetPercent((CurrentHealth/MaxHealth)); //Takes current hp and sets progression bar as a percent of currrent/max
}

void UBossBarWidget::DeleteUI()
{
	RemoveFromParent(); //Removes UI on boss death (called by boss before dying)
}
