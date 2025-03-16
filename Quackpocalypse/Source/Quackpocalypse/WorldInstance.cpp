// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldInstance.h"

#include "Kismet/GameplayStatics.h"


void UWorldInstance::Init()
{
	Super::Init();
	UE_LOG(LogTemp, Warning, TEXT("Initialised"))
	
}

void UWorldInstance::SetCurrentWorldLogic(FString LevelKey)
{
	if(WorldLogicManagers.Contains(LevelKey))
	{
		UE_LOG(LogTemp, Warning, TEXT ("%s"), *LevelKey)
		if(CurrentWorldLogic)
		{
			CurrentWorldLogic = nullptr;
		}
		FTimerHandle LoadTimer;
		FLatentActionInfo LatentInfo;
		UGameplayStatics::LoadStreamLevel(this, "West", true, true, LatentInfo);
		GetWorld()->GetTimerManager().SetTimer(LoadTimer, [this, LevelKey]()
		{
			OnLevelLoaded(LevelKey);
		}, 0.1f, false);
	}
}

void UWorldInstance::OnLevelLoaded(FString LevelKey)
{
	TArray<AActor*> WorldLogic;
	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), AWorldLogicManager::StaticClass(), FName(LevelKey), WorldLogic);
	CurrentWorldLogic = Cast<AWorldLogicManager>(WorldLogic[0]);
	WorldLogic.Empty();
		
	CurrentWorldLogic->OnLevelStart();
}

