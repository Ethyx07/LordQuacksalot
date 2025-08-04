// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldInstance.h"

#include "LobbyLogicManager.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/NPCs/LordQuacksalotNPC.h"


class ALordQuacksalotNPC;

void UWorldInstance::Init()
{
	Super::Init();
	
}

void UWorldInstance::SetCurrentWorldLogic(FString LevelKey, bool bReturningToLobby)
{
	if(GetWorld()->GetFirstPlayerController())
	{
		APaperPlayer* Player = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
		if(Player)
		{
			Player->bFollowCamera = false;
		}
	}
	
	if(WorldLogicManagers.Contains(LevelKey))
	{
		UE_LOG(LogTemp, Warning, TEXT ("%s"), *LevelKey)
		if(CurrentWorldLogic)
		{
			CurrentWorldLogic = nullptr;
		}
		
		FTimerHandle LoadTimer;
		FLatentActionInfo LatentInfo;
		UGameplayStatics::LoadStreamLevel(this, FName(LevelKey), true, true, LatentInfo); //Streams level but waits 0.2s before next method to ensure new level manager has loaded
		GetWorld()->GetTimerManager().SetTimer(LoadTimer, [this, LevelKey, bReturningToLobby]()
		{
			OnLevelLoaded(LevelKey, bReturningToLobby);
		}, 0.2f, false);
	}
}

void UWorldInstance::OnLevelLoaded(FString LevelKey, bool bReturningToLobby)
{
	TArray<AActor*> WorldLogic;
	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), AWorldLogicManager::StaticClass(), FName(LevelKey), WorldLogic);

	CurrentWorldLogic = Cast<AWorldLogicManager>(WorldLogic[0]); //Gets logic manager with key tag and since there should only be 1 it will always be index 0
	WorldLogic.Empty();

	FLatentActionInfo LatentInfo;
	if(WorldLogicManagers.Contains(CurrentKey)) //Checks if there is a current key value and unloads that level ensures that areas not in use are unloaded
	{
		UGameplayStatics::UnloadStreamLevel(this, FName(CurrentKey), LatentInfo, true);
	}
	if(!CurrentKey.IsEmpty() && LevelKey == "Lobby") //Removes LordQ from respawning after returning to lobby and forcing the dialogue stuff again
	{
		ALordQuacksalotNPC* QuackNPC = Cast<ALordQuacksalotNPC>(UGameplayStatics::GetActorOfClass(GetWorld(), ALordQuacksalotNPC::StaticClass()));
		QuackNPC->Despawn();
	}
	CurrentKey = LevelKey;
	if(bReturningToLobby) //Only calls on level return for lobby because it has extra cleanup to do
	{
		Cast<ALobbyLogicManager>(CurrentWorldLogic)->OnLevelReturn();
	}
	else
	{
		CurrentWorldLogic->OnLevelStart();
	}
	
}

AWorldLogicManager* UWorldInstance::GetCurrentLogic()
{
	return CurrentWorldLogic;
}

void UWorldInstance::UpdateRotationValue(float RotationValue)
{
	RotationMultiplier = RotationValue;
	APaperPlayer* UpdatePlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	if(UpdatePlayer)
	{
		UpdatePlayer->RotationModifier = RotationMultiplier;
		
	}
}

