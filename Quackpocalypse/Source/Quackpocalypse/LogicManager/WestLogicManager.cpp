// Fill out your copyright notice in the Description page of Project Settings.


#include "WestLogicManager.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Enemy/SheriffDuck.h"
#include "FMODEvent.h"
#include "fmod_studio.hpp"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

/*
 * Logic manager for the wild west level. Controls spawning, area and tracks player progression within it. The controller/brains of the wild west level
 */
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
	CurrentAreaIndex = 0;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox = AreaData[CurrentAreaIndex].ExitBox;
	
	FVector AreaLight = CurrentExitBox->GetActorLocation() + FVector(0,0,210);
	NextAreaLight->SetActorLocation(AreaLight);
	
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations;
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn; //Ensures player always spawns as spawn actor doesnt like players spawning too close to bounding boxes
	LevelPlayer = GetWorld()->SpawnActor<AWesternPlayer>(PlayerClass, Params);
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	
	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy(); //Need to spawn the new player, destroy the old after possession has occurred
	LevelPlayer->FollowCamera = MainCamera;

	if(CurrentExitBox)
	{
		CurrentExitBox->OnActorBeginOverlap.AddDynamic(this, &AWestLogicManager::OnExitBoxEntered);
	}
	bInitialEncounter = true;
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
		else
		{
			EnterNextArea(CurrentAreaIndex);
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
	for(AActor* Enemy : Enemies) //Spawned in the persistent scene and so need cleanup on level end
	{
		Cast<ACowboyDuck>(Enemy)->bClearFootsteps = true;
		Cast<ACowboyDuck>(Enemy)->StopAudio();
		Enemy->Destroy();
	}
	for(AActor* Proj : Projectiles) //Removes as they otherwise would remain in the persistent level. Cleans up level
	{
		Proj->Destroy();
		
	}
}

void AWestLogicManager::LoadNextSection() //Updates to the second area, updating area data
{
	
	CurrentExitBox->OnActorBeginOverlap.RemoveDynamic(this, &AWestLogicManager::OnExitBoxEntered); //Updating area data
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
	

	CurrentExitBox->OnActorBeginOverlap.AddDynamic(this, &AWestLogicManager::OnExitBoxEntered);
}

void AWestLogicManager::LoadFinalSection() //Loads the final section prior to the boss fight
{
	bInFinalArea = true;
	LevelPlayer->bInFinalArea = true;
	EnterFinalArea();
	CurrentAreaIndex = AreaData.Num() - 1;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox->SetActorEnableCollision(false);
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations;
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	bEnemyCanSpawn = true;
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
}

void AWestLogicManager::OnExitBoxEntered(AActor* BoxActor, AActor* OverlappedActor) //Each box actor increments the index by 1 and calls either next or final section function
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
		int spawnIndex = FMath::RandRange(0,EnemySpawnLocations.Num()-1); //Index used to pick a random spawn location
		AActor* TempActor;
		if(bInitialEncounter) //Scripted first encounter called once otherwise its main enemies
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
				SpawnedDuck->Spawner = EnemySpawnLocations[spawnIndex]; //Sets the spawner to that location, prevents that spawner from being used again until that duck is defeated
				ACowboyDuckController* DuckController = Cast<ACowboyDuckController>(SpawnedDuck->GetController());
				DuckController->FleeLocation =  EnemySpawnLocations[spawnIndex]->FleeDirection; //Sets where it will flee to upon player reaching the goal for each area
				SpawnedDuck->EnemyFlipbook->SetRelativeRotation(LevelPlayer->FlipbookComponent->GetRelativeRotation());
			}
		}
	}
	if(bInitialEncounter)
	{
		bEnemyCanSpawn = false; //Prevents more spawning from occurring when the training encounter is being completed
	}
	GetWorld()->GetTimerManager().SetTimer(SpawnTimer, this, &AWestLogicManager::StartAreaSpawning, 0.5f, false); //New enemy spawns every 0.5s
}

void AWestLogicManager::StartBossFight() //Starts the boss encounter, cancelling the rest of the spawns and only spawning the boss
{
	ACowboyDuck* SheriffBoss = Cast<ACowboyDuck>(BossSpawner->SpawnEnemy(BossClass));
	if(SheriffBoss)
	{
		SheriffBoss->Spawner = BossSpawner;
		SheriffBoss->TrophySpawnLocation = TrophySpawnLocation->GetActorLocation();
		SheriffBoss->EnemyFlipbook->SetRelativeRotation(LevelPlayer->FlipbookComponent->GetRelativeRotation());
	}
}





