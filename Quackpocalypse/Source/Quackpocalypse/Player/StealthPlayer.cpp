// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthPlayer.h"

#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Enemy/GhostEnemy.h"


void AStealthPlayer::RevealPressed()
{
	UE_LOG(LogTemp, Warning, TEXT("Visible"))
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

void AStealthPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if(RevealAction)
	{
		EnhancedInputComponent->BindAction(RevealAction, ETriggerEvent::Started, this, &AStealthPlayer::RevealPressed);
		EnhancedInputComponent->BindAction(RevealAction, ETriggerEvent::Completed, this, &AStealthPlayer::RevealReleased);
	}
}

