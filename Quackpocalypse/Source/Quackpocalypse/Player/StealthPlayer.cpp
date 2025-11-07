// Fill out your copyright notice in the Description page of Project Settings.


#include "StealthPlayer.h"

#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/Enemy/GhostEnemy.h"
#include "Quackpocalypse/LogicManager/StealthLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"

/*
 * The actor that extends from paper player, primarily for any stealth based levels
 */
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
	SetPauseMenu(); //Sets the pause menu to display stealth controls
	MovementSpeed =  GetCharacterMovement()->MaxWalkSpeed;
}

void AStealthPlayer::MoveVert(const FInputActionValue& Value)
{
	if(PlayerPossessionState != PossessionState::Possessed) //Player cannot move if possessed
	{
		FVector2D MovementVector = Value.Get<FVector2D>();

		if(!MovementVector.IsNearlyZero())
		{
			if (MovementVector.X < 0 && !bIsFlipped)
			{
				bIsFlipped = true;
				FlipbookComponent->SetRelativeRotation(PlayerDefaultRotation + FRotator(0,180,0));
			}
			else if(MovementVector.X > 0 && bIsFlipped)
			{
				bIsFlipped = false;
				FlipbookComponent->SetRelativeRotation(PlayerDefaultRotation);
			}
			FVector MoveDirection = (MovementVector.X * GetActorRightVector() + MovementVector.Y * GetActorForwardVector());

			MoveDirection.Z = 0.0f;
			AddMovementInput(MoveDirection);
			
			if(CurrentMovementState == CharacterMovementState::Neutral) //Prevents player from walking while midair or dashing
				{
				if(!bRevealing)
				{
					if(WalkFlipbook) //Ensures there is a walk flipbook to call from
						{
						FlipbookComponent->SetFlipbook(WalkFlipbook);	
						}
				}
				else
				{
					if(StealthFlipbook) //Ensures there is a flipbook to be used
						{
						FlipbookComponent->SetFlipbook(StealthFlipbook);	
						}
				}
			
				}
		}
		
	}
	
}

void AStealthPlayer::MoveDepth(const FInputActionValue& Value)
{
	if(PlayerPossessionState != PossessionState::Possessed) //Player cannot move if possessed
		{
		FVector2D MovementVector = Value.Get<FVector2D>();

		if(!MovementVector.IsNearlyZero())
		{
			FVector MoveDirection = (MovementVector.Y * GetActorRightVector() + MovementVector.X * GetActorForwardVector());

			MoveDirection.Z = 0.0f;
			AddMovementInput(MoveDirection);
			if(CurrentMovementState == CharacterMovementState::Neutral) //Picks moving anims when player is not falling or dashing
				{
				if(!bRevealing) //Walk if false sneak if true
					{
					if(WalkFlipbook) 
					{
						FlipbookComponent->SetFlipbook(WalkFlipbook);	
					}
					}
				else
				{
					if(StealthFlipbook)
					{
						FlipbookComponent->SetFlipbook(StealthFlipbook);
					}
				}
			
				}
		}
		
		
		}
	
}

void AStealthPlayer::RevealPressed()
{
	if(PlayerPossessionState != PossessionState::Possessed)
	{
		bRevealing = true;
		GetCharacterMovement()->MaxWalkSpeed = MovementSpeed/5;
		TArray<AActor*> GhostEnemies;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGhostEnemy::StaticClass(), GhostEnemies);
		for(AActor* Enemy : GhostEnemies)
		{
			if(AGhostEnemy* TempEnemy = Cast<AGhostEnemy>(Enemy)) //All ghost enemies begin becoming visible
			{
				TempEnemy->BecomeVisible();
			}
		}
	}
	
}

void AStealthPlayer::RevealReleased() //Hides enemies and returns player movement to its normal speed upon releasing the reveal button
{
	bRevealing = false;
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
	TArray<AActor*> GhostEnemies;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGhostEnemy::StaticClass(), GhostEnemies);
	for(AActor* Enemy : GhostEnemies)
	{
		if(AGhostEnemy* TempEnemy = Cast<AGhostEnemy>(Enemy)) //All Ghost Enemies become invisible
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
	PlayAudio(PossessionAudio);
	if(PossessionWidget)
	{
		if(PossessionCounter >= 10)
		{
			PossessionWidget->ShowPossession();
			CurrentPossessionValue = MaxPossessionValue;
			return;
		}
		PossessionWidget->ShowPossession();
		CurrentPossessionValue = 5 * PossessionCounter; //Current possession value starts higher and higher the more the player is possessed
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		PlayerPossessionState = PossessionState::Possessed;
		FlipbookComponent->SetFlipbook(PossessionFlipbook);
	}
}

void AStealthPlayer::EndPossession()
{
	PlayerPossessionState = PossessionState::Protected;
	PossessionEnemy->EndPossession();
	GetCharacterMovement()->MovementMode = MOVE_Walking;
	StopAudio(PossessionAudio);
	if(PossessionWidget)
	{
		PossessionWidget->HidePossession();
		bLeftPressed = false;
		bRightPressed = false;
	}
	GetWorld()->GetTimerManager().SetTimer(ProtectionTimer, this, &AStealthPlayer::ResetProtection, 5, false); //Gives possession protection for 5s after getting free
}

void AStealthPlayer::ShakeRight()
{
	if(!bRightPressed && PlayerPossessionState == PossessionState::Possessed) //If right has not been pressed it has to before left can then be pressed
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
	if(!bLeftPressed && PlayerPossessionState == PossessionState::Possessed) //If left is false left must be pressed then right, creates a back and forth between left and right
	{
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

void AStealthPlayer::ResetProtection() //Resets the possession status to neutral
{
	PlayerPossessionState = PossessionState::Neutral;
}

void AStealthPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) //Binds actions for player to controls/inputs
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
	
}

void AStealthPlayer::Tick(float DeltaSeconds)
{
	if(!bInCinematic && PlayerPossessionState != PossessionState::Possessed) //Super is only ran when the player isn't possessed or in a level cinematic
	{
		Super::Tick(DeltaSeconds);
	}
	
	if(PlayerPossessionState == PossessionState::Possessed) //Counter for possession and its build up
	{
		CurrentPossessionValue += 1 * DeltaSeconds * (PossessionCounter);
		PossessionWidget->UpdateProgress(CurrentPossessionValue/MaxPossessionValue);
		UE_LOG(LogTemp, Warning, TEXT("%f"), CurrentPossessionValue)
	}
	if(CurrentPossessionValue >= MaxPossessionValue && !bGameOver) //Once player has become possessed, level failed and it resets
	{
		StopAudio(PossessionAudio);
		bGameOver = true;
		UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
		AStealthLogicManager* StealthLogic = Cast<AStealthLogicManager>(WorldInstance->GetCurrentLogic());
		StealthLogic->OnLevelEnd();
		WorldInstance->SetCurrentWorldLogic("Lobby", true);
	}
	
}
void AStealthPlayer::SetPauseMenu() //Sets Pause menu controls to the stealth level, if no pause menu, it creates it
{
	if(PauseMenuWidget)
	{
		float Sens = Cast<UWorldInstance>(GetWorld()->GetGameInstance())->RotationMultiplier;
		PauseMenuWidget->SetControlsDisplay("Stealth"); //Sets the controls for the pause menu to display from the "Stealth" Row of the data table
		PauseMenuWidget->SetSensitivityBar(Sens); //Updates sensitivity bar from its default value to current sensitivity
	}
	else
	{
		PauseMenuWidget = CreateWidget<UPauseMenuWidget>(MainPlayerController, PauseMenuClass);
		PauseMenuWidget->AddToViewport();
		SetPauseMenu();
	}
}

void AStealthPlayer::Look(const FInputActionValue& Value)
{
	if(PlayerPossessionState != PossessionState::Possessed)
	{
		Super::Look(Value);	
	}
	
}


