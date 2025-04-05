// Fill out your copyright notice in the Description page of Project Settings.


#include "SheriffDuck.h"

#include "Kismet/GameplayStatics.h"

ASheriffDuck::ASheriffDuck() : Super()
{
	if(BossWidgetClass)
	{
		BossUI = CreateWidget<UBossBarWidget>(GetWorld()->GetFirstPlayerController(), BossWidgetClass);
		if(BossUI)
		{
			BossUI->SetupUI(BossName, EnemyHealth);
		}
	}
}

void ASheriffDuck::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	Super::DealDamage_Implementation(HitActor, FiredActor);
	BossUI->UpdateUI(EnemyHealth);
	FVector SpawnLocation = GetActorLocation();
	FRotator SpawnRotation = GetActorRotation();
	if(EnemyHealth <= 0)
	{
		GetWorld()->SpawnActor(TrophyClass, &SpawnLocation, &SpawnRotation);
		BossUI->DeleteUI();
	}
	
}
