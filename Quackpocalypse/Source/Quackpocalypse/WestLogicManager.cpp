// Fill out your copyright notice in the Description page of Project Settings.


#include "WestLogicManager.h"

#include "CowboyDuckController.h"
#include "PaperPlayer.h"
#include "SheriffDuck.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

void AWestLogicManager::OnLevelStart()
{
	Super::OnLevelStart();
	UE_LOG(LogTemp, Warning, TEXT("Cowboy moments"))
	APaperPlayer* TempPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	TempPlayer->bFollowCamera = false;

	CurrentCamera = AreaData[CurrentAreaIndex].AreaCamera;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox = AreaData[CurrentAreaIndex].ExitBox;
	FVector AreaLight = CurrentExitBox->GetActorLocation() + FVector(0,0,210);
	NextAreaLight->SetActorLocation(AreaLight);
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations;
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	CurrentBounds->SetActorEnableCollision(true);
	PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	LevelPlayer = GetWorld()->SpawnActor<AWesternPlayer>(PlayerClass);
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	
	TempPlayer->GetController()->Possess(LevelPlayer);
	TempPlayer->Destroy();
	
	PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);

	if(CurrentExitBox)
	{
		CurrentExitBox->OnActorBeginOverlap.AddDynamic(this, &AWestLogicManager::OnExitBoxEntered);
	}
	StartAreaSpawning();
}

void AWestLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
	if(LevelPlayer->CurrentKills >= CurrentGoal)
	{
		bEnemyCanSpawn = false;
		TArray<AActor*> SpawnedEnemies;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACowboyDuck::StaticClass(), SpawnedEnemies);
		for (auto SpawnedEnemy : SpawnedEnemies)
		{
			ACowboyDuck* TempEnemy = Cast<ACowboyDuck>(SpawnedEnemy);
			TempEnemy->Flee();
		}
		LevelPlayer->CurrentKills = CurrentGoal;
		if(bInFinalArea)
		{
			StartBossFight();
		}
		
		NextAreaLight->SetBrightness(100);
	}
}

void AWestLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
}

void AWestLogicManager::LoadNextSection()
{
	CurrentBounds->SetActorEnableCollision(false);
	CurrentExitBox->OnActorBeginOverlap.RemoveDynamic(this, &AWestLogicManager::OnExitBoxEntered); //Updating area data
	CurrentCamera = AreaData[CurrentAreaIndex].AreaCamera;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentExitBox = AreaData[CurrentAreaIndex].ExitBox;
	CurrentBounds->SetActorEnableCollision(true);
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations; //Updating enemy spawn data
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	bEnemyCanSpawn = true;
	
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	NextAreaLight->SetBrightness(0);
	FVector AreaLight = CurrentExitBox->GetActorLocation() + FVector(0,0,210);
	NextAreaLight->SetActorLocation(AreaLight);
	PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);
	

	CurrentExitBox->OnActorBeginOverlap.AddDynamic(this, &AWestLogicManager::OnExitBoxEntered);
}

void AWestLogicManager::LoadFinalSection()
{
	bInFinalArea = true;
	CurrentBounds->SetActorEnableCollision(false);
	CurrentAreaIndex = AreaData.Num() - 1;
	CurrentCamera = AreaData[CurrentAreaIndex].AreaCamera;
	CurrentBounds = AreaData[CurrentAreaIndex].AreaBounds;
	CurrentGoal = AreaData[CurrentAreaIndex].TargetGoal;
	CurrentBounds->SetActorEnableCollision(true);
	
	EnemySpawnLocations = EnemySpawnArea[CurrentAreaIndex].SpawnLocations;
	EnemyNavAreas = EnemySpawnArea[CurrentAreaIndex].NavArea;
	bEnemyCanSpawn = true;
	
	LevelPlayer->SetActorLocation(AreaData[CurrentAreaIndex].SpawnLocation->GetActorLocation());
	PlayerController->SetViewTargetWithBlend(CurrentCamera, 0.5);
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
		AActor* TempActor = EnemySpawnLocations[spawnIndex]->SpawnEnemy();
		if(TempActor)
		{
			ACowboyDuck* SpawnedDuck = Cast<ACowboyDuck>(TempActor);
			if(SpawnedDuck)
			{
				SpawnedDuck->Spawner = EnemySpawnLocations[spawnIndex];
				ACowboyDuckController* DuckController = Cast<ACowboyDuckController>(SpawnedDuck->GetController());
				DuckController->FleeLocation =  EnemySpawnLocations[spawnIndex]->FleeDirection;
				//SpawnedDuck->SetNavigationRegion(EnemyNavAreas[CurrentAreaIndex]);
			}
		}
	}
	GetWorld()->GetTimerManager().SetTimer(SpawnTimer, this, &AWestLogicManager::StartAreaSpawning, 0.5f, false);
}

void AWestLogicManager::StartBossFight()
{
	ASheriffDuck* SheriffBoss = Cast<ASheriffDuck>(BossSpawner->SpawnEnemy());
	if(SheriffBoss)
	{
		SheriffBoss->Spawner = BossSpawner;
		SheriffBoss->TrophySpawnLocation = TrophySpawnLocation->GetActorLocation();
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


