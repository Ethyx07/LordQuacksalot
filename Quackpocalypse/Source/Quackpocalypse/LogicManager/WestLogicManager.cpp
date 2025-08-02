// Fill out your copyright notice in the Description page of Project Settings.


#include "WestLogicManager.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Enemy/SheriffDuck.h"
#include "FMODEvent.h"
#include "fmod_studio.hpp"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

AWestLogicManager::AWestLogicManager()
{
	AudioComponent = CreateDefaultSubobject<UFMODAudioComponent>(TEXT("Audio Component"));
	AudioComponent->SetupAttachment(RootComponent);
}

void AWestLogicManager::OnLevelStart() //Gets the current player and removes them. Sets all the values using the struct
{
	
	Super::OnLevelStart();
	UE_LOG(LogTemp, Warning, TEXT("Cowboy moments"))
	APaperPlayer* TempPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	TempPlayer->bFollowCamera = false;
	
	CurrentAreaIndex = 0;
	CurrentCamera = AreaData[CurrentAreaIndex].AreaCamera;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox = AreaData[CurrentAreaIndex].ExitBox;
	
	FVector AreaLight = CurrentExitBox->GetActorLocation() + FVector(0,0,210);
	NextAreaLight->SetActorLocation(AreaLight);
	
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations;
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	LevelPlayer = GetWorld()->SpawnActor<AWesternPlayer>(PlayerClass);
	
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	UE_LOG(LogTemp, Warning, TEXT("%hhd"), CurrentBounds->GetActorEnableCollision())
	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy(); //Need to spawn the new player, destroy the old after possession has occurred
	
	PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);

	if(CurrentExitBox)
	{
		CurrentExitBox->OnActorBeginOverlap.AddDynamic(this, &AWestLogicManager::OnExitBoxEntered);
	}
	bInitialEncounter = true;
	//StartAreaSpawning();
}

void AWestLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
	if(bInitialEncounter){
		bInitialEncounter = false;
		LevelPlayer->CurrentKills = 0;
		bBestieKilled = true;
	}
	if(LevelPlayer->CurrentKills >= CurrentGoal)
	{
		
		bEnemyCanSpawn = false;
		TArray<AActor*> SpawnedEnemies;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACowboyDuck::StaticClass(), SpawnedEnemies);
		for (auto SpawnedEnemy : SpawnedEnemies) //If reached goal all other enemies currently spawned flee
		{
			ACowboyDuck* TempEnemy = Cast<ACowboyDuck>(SpawnedEnemy);
			TempEnemy->Flee();
		}
		LevelPlayer->CurrentKills = CurrentGoal;
		if(bInFinalArea) //bInFinalArea gets set to true after entering the final area. Boss spawns after reaching the goal for the final area
		{
			StartBossFight();
		}
		
		NextAreaLight->SetBrightness(100); //Sets the brightness for the exit area 
	}
}

void AWestLogicManager::OnLevelEnd() //On completing the level all enemies and projectiles are destroyed
{
	bEnemyCanSpawn = false;
	TArray<AActor*> Enemies;
	TArray<AActor*>Projectiles;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACowboyDuck::StaticClass(), Enemies);
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABulletProjectile::StaticClass(), Projectiles);
	for(AActor* Enemy : Enemies)
	{
		Cast<ACowboyDuck>(Enemy)->bClearFootsteps = true;
		Cast<ACowboyDuck>(Enemy)->StopAudio();
		Enemy->Destroy();
	}
	for(AActor* Proj : Projectiles)
	{
		Proj->Destroy();
		
	}
}

void AWestLogicManager::LoadNextSection()
{
	
	CurrentExitBox->OnActorBeginOverlap.RemoveDynamic(this, &AWestLogicManager::OnExitBoxEntered); //Updating area data
	//CurrentCamera->SetActorLocationAndRotation(AreaData[CurrentAreaIndex].AreaCamera->GetActorLocation(), AreaData[CurrentAreaIndex].AreaCamera->GetActorRotation());
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox = AreaData[CurrentAreaIndex].ExitBox;
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations; //Updating enemy spawn data
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	bEnemyCanSpawn = true;
	
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	NextAreaLight->SetBrightness(0);
	FVector AreaLight = CurrentExitBox->GetActorLocation() + FVector(0,0,210);
	NextAreaLight->SetActorLocation(AreaLight);
	//PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);
	

	CurrentExitBox->OnActorBeginOverlap.AddDynamic(this, &AWestLogicManager::OnExitBoxEntered);
}

void AWestLogicManager::LoadFinalSection()
{
	bInFinalArea = true;
	LevelPlayer->bInFinalArea = true;
	EnterFinalArea();
	CurrentAreaIndex = AreaData.Num() - 1;
	//CurrentCamera->SetActorLocationAndRotation(AreaData[CurrentAreaIndex].AreaCamera->GetActorLocation(), AreaData[CurrentAreaIndex].AreaCamera->GetActorRotation());
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox->SetActorEnableCollision(false);
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations;
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	bEnemyCanSpawn = true;
	//LevelPlayer->FlipbookComponent->SetRelativeRotation(FRotator(0,0,0));
	//LevelPlayer->PlayerDefaultRotation = FRotator(0,0,0);
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	//PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);
}

void AWestLogicManager::OnExitBoxEntered(AActor* BoxActor, AActor* OverlappedActor)
{
	if(OverlappedActor == LevelPlayer)
	{
		if(LevelPlayer->CurrentKills >= CurrentGoal)
		{
			CurrentAreaIndex += 1;
			if(CurrentAreaIndex >= AreaData.Num() - 1)
			{
				LoadFinalSection();
			}
			else
			{
				LoadNextSection();
			}
		}
	}
}

void AWestLogicManager::StartAreaSpawning()
{
	if(bEnemyCanSpawn && EnemySpawnLocations.Num() > 0)
	{
		int spawnIndex = FMath::RandRange(0,EnemySpawnLocations.Num()-1);
		AActor* TempActor;
		if(bInitialEncounter)
		{
			spawnIndex = 0;
			TempActor = EnemySpawnLocations[spawnIndex]->SpawnEnemy(BillyJrClass);
		}
		else
		{
			TempActor = EnemySpawnLocations[spawnIndex]->SpawnEnemy(MainEnemyClass);
		}
		
		if(TempActor)
		{
			ACowboyDuck* SpawnedDuck = Cast<ACowboyDuck>(TempActor);
			if(SpawnedDuck)
			{
				SpawnedDuck->Spawner = EnemySpawnLocations[spawnIndex];
				ACowboyDuckController* DuckController = Cast<ACowboyDuckController>(SpawnedDuck->GetController());
				DuckController->FleeLocation =  EnemySpawnLocations[spawnIndex]->FleeDirection;
				SpawnedDuck->EnemyFlipbook->SetRelativeRotation(LevelPlayer->FlipbookComponent->GetRelativeRotation());
				//SpawnedDuck->SetNavigationRegion(EnemyNavAreas[CurrentAreaIndex]);
			}
		}
	}
	if(bInitialEncounter)
	{
		bEnemyCanSpawn = false;
	}
	GetWorld()->GetTimerManager().SetTimer(SpawnTimer, this, &AWestLogicManager::StartAreaSpawning, 0.5f, false); //New enemy spawns every 0.5s
}

void AWestLogicManager::StartBossFight()
{
	ACowboyDuck* SheriffBoss = Cast<ACowboyDuck>(BossSpawner->SpawnEnemy(BossClass));
	if(SheriffBoss)
	{
		SheriffBoss->Spawner = BossSpawner;
		SheriffBoss->TrophySpawnLocation = TrophySpawnLocation->GetActorLocation();
		SheriffBoss->EnemyFlipbook->SetRelativeRotation(LevelPlayer->FlipbookComponent->GetRelativeRotation());
		UE_LOG(LogTemp, Warning, TEXT("Boss Encounter"));
	}
}

FVector AWestLogicManager::GetCurrentCameraPos()
{
	if(CurrentCamera)
	{
		return CurrentCamera->GetActorLocation();
	}
	return FVector(0,0,0);
	
}

ACameraActor* AWestLogicManager::GetCamera()
{
	return CurrentCamera;
}




