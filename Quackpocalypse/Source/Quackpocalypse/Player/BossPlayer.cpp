// Fill out your copyright notice in the Description page of Project Settings.


#include "BossPlayer.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/BossLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"

void ABossPlayer::Interact()
{
	Super::Interact();
	if(!bInDialogue)
	{
		DialogueFinished();	
	}
	
}

void ABossPlayer::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	if(CurrentMovementState != CharacterMovementState::Dash) //Damage not dealt if player is dashing
    	{
    		PlayerHealth -= 1;
    		PlayerDataWidget->UpdateHealth(PlayerHealth);
    		if(PlayerHealth <= 0)
    		{
    			UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
    			ABossLogicManager* LogicManager = Cast<ABossLogicManager>(WorldInstance->GetCurrentLogic());
    			LogicManager->OnLevelEnd(); //Calls level end which does cleanup before the player is returned to lobby
    			WorldInstance->SetCurrentWorldLogic("Lobby", true);
    		}
    	}
}
