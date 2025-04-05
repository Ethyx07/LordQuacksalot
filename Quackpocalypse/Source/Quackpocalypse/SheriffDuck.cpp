// Fill out your copyright notice in the Description page of Project Settings.


#include "SheriffDuck.h"

#include "CowboyDuckController.h"
#include "WesternPlayer.h"
#include "WestLogicManager.h"
#include "WorldInstance.h"
#include "Kismet/GameplayStatics.h"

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
		}
	}
}

void ASheriffDuck::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	EnemyHealth -= 1;
	BossUI->UpdateUI(EnemyHealth);
	
	if(EnemyHealth <= 0)
	{
		FRotator SpawnRotation = FRotator(0,90, 0);
		EnemyFlipbook->SetFlipbook(DieFlipbook);
		GetWorld()->SpawnActor(TrophyClass, &TrophySpawnLocation, &SpawnRotation);
		if(BossUI)
		{
			BossUI->DeleteUI();
		}
		GetWorld()->GetTimerManager().SetTimer(ActionTimer, this, &ASheriffDuck::EnemyDespawn, EnemyFlipbook->GetFlipbookLength(), false);

		
	}
	
}

void ASheriffDuck::EnemyDespawn()
{
	Cast<ACowboyDuckController>(GetController())->BlackboardComponent->ClearValue("bCanShoot");
	Cast<ACowboyDuckController>(GetController())->UnPossess();
	
}
