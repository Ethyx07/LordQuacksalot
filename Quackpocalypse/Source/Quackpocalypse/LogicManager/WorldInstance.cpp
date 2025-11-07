// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldInstance.h"

#include "LobbyLogicManager.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/NPCs/LordQuacksalotNPC.h"
/*
 * The world instance that persists over each level change. Controls the logic for setting up the logic managers and loading and unloading each level
 */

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
	
	if(WorldLogicManagers.Contains(LevelKey)) //Ensures that the key being called is in the list of levels, if not there is no level for it to call
	{
		if(!bReturningToLobby)
		{
			ShowSplashscreen(); //Spawns splashscreen before level loads
		}
		
		if(CurrentWorldLogic) //If there is already a current world logic will nullptr it to reset it
		{
			CurrentWorldLogic = nullptr;
		}
		float LoadTime = 3.0f; //Keeps loading screen up when not returning to lobby
		if(bReturningToLobby) //When returning to lobby it quickly jolts back
		{
			LoadTime = 0.1f;
		}
		FTimerHandle LoadTimer;
		FLatentActionInfo LatentInfo;
		UGameplayStatics::LoadStreamLevel(this, FName(LevelKey), true, true, LatentInfo); //Streams level but waits 0.2s before next method to ensure new level manager has loaded and level cleanup is complete
		GetWorld()->GetTimerManager().SetTimer(LoadTimer, [this, LevelKey, bReturningToLobby]()
		{
			OnLevelLoaded(LevelKey, bReturningToLobby);
		}, LoadTime, false);
	}
}

void UWorldInstance::OnLevelLoaded(FString LevelKey, bool bReturningToLobby)
{
	if(!bReturningToLobby)
	{
		HideSplashscreen(); //Hides splash screen on level being loaded in
	}
	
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
		if(bFromBoss) //If returning from boss area it activates the boss hint check
		{
			Cast<ALobbyLogicManager>(CurrentWorldLogic)->StartHintTimer(CurrStoredState, BossFailCounter.FindChecked(CurrStoredState));
			bFromBoss = false;
		}
	}
	else
	{
		CurrentWorldLogic->OnLevelStart();
	}
	
}

void UWorldInstance::UpdateDeathCounter()
{
	BossFailCounter.FindChecked(CurrStoredState) += 1;
	UE_LOG(LogTemp,Warning, TEXT("Stage: %s, Deaths: %d"), *LevelStateToText(CurrStoredState), BossFailCounter.FindChecked(CurrStoredState))
	bFromBoss = true;
}

void UWorldInstance::ShowSplashscreen() //Creates and adds splashscreen to viewport
{
	if(!SplashScreenClass)
	{
		return;
	}
	if(!SplashScreenActive)
	{
		SplashScreenActive = CreateWidget<UUserWidget>(this, SplashScreenClass);
	}
	if(SplashScreenActive && !SplashScreenActive->IsInViewport())
	{
		SplashScreenActive->AddToViewport(100);
	}
}

void UWorldInstance::HideSplashscreen() //Hides splashscreen upon load completing
{
	/*if(SplashScreenActive)
	{
		SplashScreenActive->RemoveFromParent();
		SplashScreenActive = nullptr;
	}*/
}

FString UWorldInstance::LevelStateToText(ELevelState Stage)
{
	switch (Stage)
	{
	case ELevelState::Platform: return TEXT("Platform");
	case ELevelState::Sneak: return TEXT("Sneak");
	case ELevelState::Run: return TEXT("Run");
	default: return TEXT("Unknown");
	}
}

AWorldLogicManager* UWorldInstance::GetCurrentLogic()
{
	return CurrentWorldLogic;
}

void UWorldInstance::UpdateRotationValue(float RotationValue) //The rotation value for the camera. Updates the sensitivity as its stored here to be carried across each level
{
	RotationMultiplier = RotationValue;
	APaperPlayer* UpdatePlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	if(UpdatePlayer)
	{
		UpdatePlayer->RotationModifier = RotationMultiplier;
	}
}

