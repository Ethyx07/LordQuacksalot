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
	if(!bInStageTwo) //Locks movement when in stage 2 to left and right
	{
		Super::MoveDepth(Value);
	}
	
}

void ABossPlayer::Look(const FInputActionValue& Value)
{
	if(!bInStageTwo) //Locks rotation when in stage 2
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
    			WorldInstance->CurrStoredState = LogicManager->CurrentState; //Sets current boss stage and runs logic for the hints at the end
    			WorldInstance->UpdateDeathCounter();
    			LogicManager->OnLevelEnd(); //Calls level end which does cleanup before the player is returned to lobby
    			WorldInstance->SetCurrentWorldLogic("Lobby", true);
    		}
    	}
}



void ABossPlayer::PlayerCaught()
{
	GetCharacterMovement()->DisableMovement();
	if(CaughtMaterial)
	{
		CaughtMaterial->SetScalarParameterValue("bCaught", true); //Sets caught material and highlights the player being "Paralysed" by Lord Q's stare
	}
	DealDamage_Implementation(this, this);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	ABossLogicManager* LogicManager = Cast<ABossLogicManager>(WorldInstance->GetCurrentLogic());
	FTimerDelegate Delegate;
	Delegate.BindUFunction(LogicManager, FName("ResetPlayerPosition")); //Creates a delegate which is used to call a function outside of this class with the timer
	GetWorld()->GetTimerManager().SetTimer(CaughtTimer, Delegate, CaughtTime, false);
	GetWorld()->GetTimerManager().SetTimer(MaterialTimer, this, &ABossPlayer::PlayerFreed, CaughtTime, false);
	
}

void ABossPlayer::PlayerFreed()
{
	GetCharacterMovement()->MovementMode = MOVE_Walking; //Allows player to move again after being caught
	if(CaughtMaterial)
	{
		CaughtMaterial->SetScalarParameterValue("bCaught", false); //Sets material back to being coloured
	}
}

void ABossPlayer::SneakPressed() //When sneaking player is slowed but isnt instantly caught by Lord Q
{
	bIsSneaking = true; //Lowers player movement for sneaking
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed/5;
}

void ABossPlayer::SneakReleased()
{
	bIsSneaking = false; //Sets player movement back to default speed
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
}

