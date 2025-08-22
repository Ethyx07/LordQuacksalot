// Fill out your copyright notice in the Description page of Project Settings.


#include "SheriffDuck.h"

#include "CowboyDuckController.h"
#include "Quackpocalypse/Player/WesternPlayer.h"
#include "Kismet/GameplayStatics.h"
/*
 * Boss sheriff duck class. Currently not used as it repeats too much with cowboy duck actor
 */
ASheriffDuck::ASheriffDuck() : Super()
{
	
}

void ASheriffDuck::BeginPlay()
{
	Cast<ACowboyDuckController>(GetController())->Controlled = this;
	if(BossWidgetClass)
	{
		BossUI = CreateWidget<UBossBarWidget>(GetWorld()->GetFirstPlayerController(), BossWidgetClass);
		if(BossUI)
		{
			BossUI->AddToViewport();
			BossUI->SetupUI(BossName, EnemyHealth);
			BossUI->UpdateUIColour(FColor::Purple); //Updates boss ui colour. Done in blueprint
		}
	}
}

void ASheriffDuck::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	Super::DealDamage_Implementation(HitActor, FiredActor);
	BossUI->UpdateUI(EnemyHealth);
	if(EnemyHealth <= 0)
	{
		FRotator SpawnRotation = FRotator(0,90, 0);
		GetWorld()->SpawnActor(TrophyClass, &TrophySpawnLocation, &SpawnRotation);
		if(BossUI)
		{
			BossUI->DeleteUI();
		}
		EnemyFlipbook->SetFlipbook(DieFlipbook);
		Cast<ACowboyDuckController>(GetController())->Dying();
		GetWorld()->GetTimerManager().SetTimer(
			ActionTimer,
			this,
			&ASheriffDuck::EnemyDespawn,
			EnemyFlipbook->GetFlipbookLength(),
			false
		);
	}
	
}

