// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthPlayer.h"

#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Enemy/GhostEnemy.h"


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

void AStealthPlayer::BeginPossession()
{
	if(PossessionWidget)
	{
		PossessionWidget->ShowPossession();
		CurrentPossessionValue = 25;
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		PlayerPossessionState = PossessionState::Possessed;
	}
}

void AStealthPlayer::EndPossession()
{
	if(PossessionWidget)
	{
		PossessionWidget->HidePossession();
		PlayerPossessionState = PossessionState::Protected;
		bLeftPressed = false;
		bRightPressed = false;
	}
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
	if(PossessAction)
	{
		EnhancedInputComponent->BindAction(PossessAction, ETriggerEvent::Completed, this, &AStealthPlayer::BeginPossession);
	}
}

void AStealthPlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if(PlayerPossessionState == PossessionState::Possessed)
	{
		CurrentPossessionValue += 1 * DeltaSeconds;
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
	}
	
}


