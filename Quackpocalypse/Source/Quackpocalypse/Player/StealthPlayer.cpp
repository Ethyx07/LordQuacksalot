// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthPlayer.h"

#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Enemy/GhostEnemy.h"
#include "Quackpocalypse/LogicManager/StealthLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"


void AStealthPlayer::BeginPlay()
{
	Super::BeginPlay();
	
	if(PossessionWidgetClass)
	{
		PossessionWidget = CreateWidget<UPossessionWidget>(MainPlayerController, PossessionWidgetClass);
		if(PossessionWidget)
		{
			PossessionWidget->AddToViewport();
			PossessionWidget->HidePossession();
		}
		
	}
	SetPauseMenu();
	MovementSpeed =  GetCharacterMovement()->MaxWalkSpeed;
}

void AStealthPlayer::RevealPressed()
{
	UE_LOG(LogTemp, Warning, TEXT("Visible"))
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed/5;
	TArray<AActor*> GhostEnemies;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGhostEnemy::StaticClass(), GhostEnemies);
	for(AActor* Enemy : GhostEnemies)
	{
		AGhostEnemy* TempEnemy = Cast<AGhostEnemy>(Enemy);
		if(TempEnemy)
		{
			TempEnemy->BecomeVisible();
		}
	}
}

void AStealthPlayer::RevealReleased()
{
	UE_LOG(LogTemp, Warning, TEXT("Invisible"))
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
	TArray<AActor*> GhostEnemies;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGhostEnemy::StaticClass(), GhostEnemies);
	for(AActor* Enemy : GhostEnemies)
	{
		AGhostEnemy* TempEnemy = Cast<AGhostEnemy>(Enemy);
		if(TempEnemy)
		{
			TempEnemy->BecomeInvisible();
		}
	}
}

void AStealthPlayer::BeginPossession(AGhostEnemy* Enemy)
{
	PossessionEnemy = Enemy;
	PossessionCounter += 1;
	GetCharacterMovement()->DisableMovement();
	/*FVector Location = GetActorLocation();
	Location.Z += 50;
	SetActorLocation(Location);*/ //For floating effect?
	if(PossessionWidget)
	{
		PossessionWidget->ShowPossession();
		CurrentPossessionValue = 5 * PossessionCounter;
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		PlayerPossessionState = PossessionState::Possessed;
	}
}

void AStealthPlayer::EndPossession()
{
	PlayerPossessionState = PossessionState::Protected;
	PossessionEnemy->EndPossession();
	GetCharacterMovement()->MovementMode = MOVE_Walking;
	if(PossessionWidget)
	{
		PossessionWidget->HidePossession();
		bLeftPressed = false;
		bRightPressed = false;
	}
	GetWorld()->GetTimerManager().SetTimer(ProtectionTimer, this, &AStealthPlayer::ResetProtection, 5, false);
}

void AStealthPlayer::ShakeRight()
{
	if(!bRightPressed && PlayerPossessionState == PossessionState::Possessed)
	{
		UE_LOG(LogTemp,Warning, TEXT("Shake Right"))
		bRightPressed = true;
		bLeftPressed = false;
		CurrentPossessionValue -= 1;
		if(CurrentPossessionValue <= 0)
		{
			CurrentPossessionValue = 0;
			EndPossession();
		}
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		PossessionWidget->UpdateWiggleText(bLeftPressed);
	}
}



void AStealthPlayer::ShakeLeft()
{
	if(!bLeftPressed && PlayerPossessionState == PossessionState::Possessed)
	{
		UE_LOG(LogTemp,Warning, TEXT("Shake Left"))
		bLeftPressed = true;
		bRightPressed = false;
		CurrentPossessionValue -= 1;
		if(CurrentPossessionValue <= 0)
		{
			CurrentPossessionValue = 0;
			EndPossession();
		}
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		PossessionWidget->UpdateWiggleText(bLeftPressed);
	}
}

void AStealthPlayer::ResetProtection()
{
	PlayerPossessionState = PossessionState::Neutral;
}


void AStealthPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if(RevealAction)
	{
		EnhancedInputComponent->BindAction(RevealAction, ETriggerEvent::Started, this, &AStealthPlayer::RevealPressed);
		EnhancedInputComponent->BindAction(RevealAction, ETriggerEvent::Completed, this, &AStealthPlayer::RevealReleased);
	}
	if(RightShakeAction)
	{
		EnhancedInputComponent->BindAction(RightShakeAction, ETriggerEvent::Completed, this, &AStealthPlayer::ShakeRight);
	}
	if(LeftShakeAction)
	{
		EnhancedInputComponent->BindAction(LeftShakeAction, ETriggerEvent::Completed, this, &AStealthPlayer::ShakeLeft);
	}
	/*if(PossessAction)
	{
		EnhancedInputComponent->BindAction(PossessAction, ETriggerEvent::Completed, this, &AStealthPlayer::BeginPossession);
	}*/
}

void AStealthPlayer::Tick(float DeltaSeconds)
{
	if(!bInCinematic)
	{
		Super::Tick(DeltaSeconds);
	}
	
	if(PlayerPossessionState == PossessionState::Possessed)
	{
		CurrentPossessionValue += 1 * DeltaSeconds * (PossessionCounter);
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		UE_LOG(LogTemp, Warning, TEXT("%f"), CurrentPossessionValue)
	}
	if(CurrentPossessionValue >= MaxPossessionValue)
	{
		UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
		AStealthLogicManager* StealthLogic = Cast<AStealthLogicManager>(WorldInstance->GetCurrentLogic());
		StealthLogic->OnLevelEnd();
		WorldInstance->SetCurrentWorldLogic("Lobby", true);
	}
	
}

void AStealthPlayer::SetPauseMenu()
{
	if(PauseMenuWidget)
	{
		PauseMenuWidget->SetControlsDisplay("Stealth");
	}
	else
	{
		PauseMenuWidget = CreateWidget<UPauseMenuWidget>(MainPlayerController, PauseMenuClass);
		PauseMenuWidget->AddToViewport();
		SetPauseMenu();
	}
}


