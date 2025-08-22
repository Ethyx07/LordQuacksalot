// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuck.h"

#include "Quackpocalypse/Widgets/BossBarWidget.h"
#include "CowboyDuckController.h"
#include "Quackpocalypse/Player/WesternPlayer.h"
#include "Quackpocalypse/LogicManager/WestLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

/**
 * The Actor class for all CowboyDucks/Shooting Enemies
 */

// Sets default values
ACowboyDuck::ACowboyDuck()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	EnemyFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	EnemyFlipbook->SetupAttachment(RootComponent);
	
}

void ACowboyDuck::Flee() //Enables enemy to flee when player reaches defeat goal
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
			BossUI->UpdateUIColour(FColor::Red);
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

void ACowboyDuck::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) //Implements damage interface specific to this enemy
{
	//IDamageable::DealDamage_Implementation(HitActor, FiredActor);
	EnemyHealth -= 1;
	AWesternPlayer* Player = Cast<AWesternPlayer>(FiredActor);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	AWestLogicManager* LogicManager = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());
	if(BossUI) //Checks if the enemy is the boss to update its ui
	{
		BossUI->UpdateUI(EnemyHealth);
	}
	if(Player && EnemyHealth <= 0) //Once player health reaches 0 this runs
	{
		if(BossUI)
		{
			BossUI->DeleteUI();
			FRotator SpawnRotation = FRotator(0,0, 0);
			GetWorld()->SpawnActor(TrophyClass, &TrophySpawnLocation, &SpawnRotation); //Spawns trophy and removes ui upon boss being defeated
		}
		if(!BossUI)
		{
			Player->CurrentKills += 1;
			LogicManager->CheckWinCondition(); //Checks if player has reached the defeat goal for that area
		}
		EnemyFlipbook->SetFlipbook(DieFlipbook);
		Cast<ACowboyDuckController>(GetController())->Dying();
		bClearFootsteps = true;
		StopAudio(); //Stops footsteps and quacking audio
		GetWorld()->GetTimerManager().SetTimer(ActionTimer, this, &ACowboyDuck::EnemyDespawn, EnemyFlipbook->GetFlipbookLength() - 0.15, false);
	}
	
}

void ACowboyDuck::EnemyDespawn() //Resets the spawner used by the enemy which allows that spawner to spawn a new enemy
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

