// Fill out your copyright notice in the Description page of Project Settings.


#include "BossPlayer.h"

#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/BossLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"


void ABossPlayer::BeginPlay()
{
	Super::BeginPlay();
	MovementSpeed = GetCharacterMovement()->MaxWalkSpeed;
	if(MaterialInterface) //Creates material instance for boss player
		{
		CaughtMaterial = UMaterialInstanceDynamic::Create(MaterialInterface, 0);
		if(CaughtMaterial)
		{
			FlipbookComponent->SetMaterial(0,CaughtMaterial);
		}
		}
}

void ABossPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if(SneakAction) //Binds the sneak action to the player
	{
		EnhancedInputComponent->BindAction(SneakAction, ETriggerEvent::Started, this, &ABossPlayer::SneakPressed);
		EnhancedInputComponent->BindAction(SneakAction, ETriggerEvent::Completed, this, &ABossPlayer::SneakReleased);
		
	}
}

void ABossPlayer::MoveDepth(const FInputActionValue& Value)
{
	if(!bInStageTwo)
	{
		Super::MoveDepth(Value);
	}
	
}

void ABossPlayer::Look(const FInputActionValue& Value)
{
	if(!bInStageTwo)
	{
		Super::Look(Value);
	}
	
}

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



void ABossPlayer::PlayerCaught()
{
	if(CaughtMaterial)
	{
		CaughtMaterial->SetScalarParameterValue("bCaught", true); //Sets caught material and highlights the player being "Paralysed" by Lord Q's stare
	}
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	ABossLogicManager* LogicManager = Cast<ABossLogicManager>(WorldInstance->GetCurrentLogic());
	LogicManager->ResetPlayerPosition();
}

void ABossPlayer::SneakPressed() //When sneaking player is slowed but isnt instantly caught by Lord Q
{
	bIsSneaking = true;
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed/5;
}

void ABossPlayer::SneakReleased()
{
	bIsSneaking = false;
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
}
