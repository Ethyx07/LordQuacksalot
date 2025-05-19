// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuck.h"

#include "Quackpocalypse/Widgets/BossBarWidget.h"
#include "CowboyDuckController.h"
#include "Quackpocalypse/Player/WesternPlayer.h"
#include "Quackpocalypse/LogicManager/WestLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACowboyDuck::ACowboyDuck()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	EnemyFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	EnemyFlipbook->SetupAttachment(RootComponent);
	
}

void ACowboyDuck::Flee()
{
	Cast<ACowboyDuckController>(GetController())->Flee();
	StopAudio();
	GetCharacterMovement()->GravityScale = 0;
}

// Called when the game starts or when spawned
void ACowboyDuck::BeginPlay()
{
	Super::BeginPlay();
	Cast<ACowboyDuckController>(GetController())->Controlled = this;
	if(BossWidgetClass)
	{
		BossUI = CreateWidget<UBossBarWidget>(GetWorld()->GetFirstPlayerController(), BossWidgetClass);
		if(BossUI) //Boss uses same class but has extra stuff added to it
		{
			BossUI->AddToViewport();
			BossUI->SetupUI(BossName, EnemyHealth);
		}
	}
	
}

// Called every frame
void ACowboyDuck::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACowboyDuck::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACowboyDuck::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	//IDamageable::DealDamage_Implementation(HitActor, FiredActor);
	EnemyHealth -= 1;
	AWesternPlayer* Player = Cast<AWesternPlayer>(FiredActor);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	AWestLogicManager* LogicManager = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());
	if(BossUI)
	{
		BossUI->UpdateUI(EnemyHealth);
	}
	if(Player && EnemyHealth <= 0)
	{
		if(BossUI)
		{
			BossUI->DeleteUI();
			FRotator SpawnRotation = FRotator(0,0, 0);
			GetWorld()->SpawnActor(TrophyClass, &TrophySpawnLocation, &SpawnRotation);
		}
		if(!BossUI)
		{
			Player->CurrentKills += 1;
			LogicManager->CheckWinCondition();
		}
		EnemyFlipbook->SetFlipbook(DieFlipbook);
		Cast<ACowboyDuckController>(GetController())->Dying();
		bClearFootsteps = true;
		StopAudio();
		GetWorld()->GetTimerManager().SetTimer(ActionTimer, this, &ACowboyDuck::EnemyDespawn, EnemyFlipbook->GetFlipbookLength() - 0.15, false);
	}
	
}

void ACowboyDuck::EnemyDespawn()
{
	Spawner->ResetSpawner();
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Spawner->GetName())
	GetRootComponent()->DestroyComponent();
	Destroy();
}

void ACowboyDuck::SetNavigationRegion(UNavigationSystemV1* NavigationSystem)
{
	//Cast<ACowboyDuckController>(GetController())->NavigationSystem = Cast<UNavigationSystemV1>(NavigationSystem);
}

void ACowboyDuck::UpdateFlipbook(UPaperFlipbook* Flipbook)
{
	EnemyFlipbook->SetFlipbook(Flipbook);
}

