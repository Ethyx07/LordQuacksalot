// Fill out your copyright notice in the Description page of Project Settings.


#include "PaperPlayer.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Quackpocalypse/Interfaces/Interactable.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Camera/CameraActor.h"
#include "FMODEvent.h"
#include "fmod_studio.hpp"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Quackpocalypse/Widgets/PaperPlayerWidget.h"
#include "Kismet/GameplayStatics.h"
#include "PaperSpriteComponent.h"
#include "StealthPlayer.h"
#include "Quackpocalypse/NPCs/NPC.h"

/**
 * Base Player Class for all Players. Controls movement and some animations
 */

// Sets default values
APaperPlayer::APaperPlayer()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	FlipbookComponent->SetupAttachment(RootComponent);

	InteractBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Interact Box"));
	InteractBox->SetupAttachment(FlipbookComponent);
	
	GetCharacterMovement()->bOrientRotationToMovement = false;

}


// Called when the game starts or when spawned
void APaperPlayer::BeginPlay()
{
	Super::BeginPlay();
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	
	RotationModifier = WorldInstance->RotationMultiplier; //Sensitivity for the Q & E camera rotation
	ClearViewport();
	TArray<AActor*> CameraActor;
	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), ACameraActor::StaticClass(), "FollowCamera", CameraActor); //Gets worlds follow camera actor
	if(CameraActor.Num() > 0)
	{
		FollowCamera = Cast<ACameraActor>(CameraActor[0]);
		CameraDefaultRotation = FollowCamera->GetActorRotation();
	}
	PlayerDefaultRotation = FlipbookComponent->GetComponentRotation();
	if(IdleFlipbook)
	{
		FlipbookComponent->SetFlipbook(IdleFlipbook);
	}

	MainPlayerController = Cast<APlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	MainPlayerController->CurrentMouseCursor = EMouseCursor::Default; //Need to set to default as returning from west level changes the cursor 
	if(MainPlayerController)
	{
		MainPlayerController->SetViewTargetWithBlend(FollowCamera, 0.1f);
		MainPlayerController->SetShowMouseCursor(false);
		if(DialogueClass)
		{
			DialogueWidget = CreateWidget<UDialogueWidget>(MainPlayerController, DialogueClass);
			if(DialogueWidget)
			{
				DialogueWidget->AddToViewport();
				DialogueWidget->PlayFAnimation();
			}
		
		}
		if(PaperPlayerClass)
		{
			PaperPlayerWidget = CreateWidget<UPaperPlayerWidget>(MainPlayerController, PaperPlayerClass);
			if(PaperPlayerWidget)
			{
				PaperPlayerWidget->AddToViewport();
				CheckInteractOverlap(); //Checks if its overlapping something to display the press f to interact button
			}
			if(PauseMenuClass)
			{
				PauseMenuWidget = CreateWidget<UPauseMenuWidget>(MainPlayerController, PauseMenuClass);
				if(PauseMenuWidget && !bInMainMenu) //Prevents collision issue when trying to press the play or quit button
				{
					PauseMenuWidget->AddToViewport();
					SetPauseMenu();
				}
			}
		}
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(MainPlayerController->GetLocalPlayer());
		if(Subsystem && InputMap)
		{
			Subsystem->AddMappingContext(InputMap, 0);
		}
	}
	
}

void APaperPlayer::SetPauseMenu()
{
	float Sens = Cast<UWorldInstance>(GetWorld()->GetGameInstance())->RotationMultiplier;
	PauseMenuWidget->SetControlsDisplay("Paper"); //Sets the controls for the pause menu to display from the "Paper" Row of the data table
	PauseMenuWidget->SetSensitivityBar(Sens);
}



void APaperPlayer::MoveDepth(const FInputActionValue& Value) //Basic depth movement, ensures that flipbook changes based on direction moved
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if(!MovementVector.IsNearlyZero())
	{
		FVector MoveDirection = (MovementVector.Y * GetActorRightVector() + MovementVector.X * GetActorForwardVector());

		MoveDirection.Z = 0.0f;
		AddMovementInput(MoveDirection);

		if(WalkFlipbook && CurrentMovementState == CharacterMovementState::Neutral  && !IsA(AStealthPlayer::StaticClass())) //Walk anim only used when not jumping
		{
		
			FlipbookComponent->SetFlipbook(WalkFlipbook);
		}
	}
}

void APaperPlayer::MoveVert(const FInputActionValue& Value) //Left right movement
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
	}
	if(WalkFlipbook && CurrentMovementState == CharacterMovementState::Neutral && !IsA(AStealthPlayer::StaticClass())) //Only sets to walk flipbook if player isnt in a different state(jumping, dashing)
	{
		FlipbookComponent->SetFlipbook(WalkFlipbook);
	}
}

void APaperPlayer::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr && !bInDialogue)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X/(1/RotationModifier)); //Multiplying wasnt working so this is the alternative
	}
}

void APaperPlayer::Jump() //Initial jump method, falling and landing are handeled seperately
{
	Super::Jump();
	PlayAudio(JumpAudio);
	if(JumpFlipbook)
	{
		FlipbookComponent->SetFlipbook(JumpFlipbook);
		CurrentMovementState = CharacterMovementState::Jump;
	}
}

void APaperPlayer::StopJumping()
{

	Super::StopJumping();
	
}

void APaperPlayer::Interact()
{
	if(bInDialogue) //Interact performs differently if in dialogue
	{
		if(DialogueWidget)
		{
			DialogueWidget->NextState(); //Goes to next state if in dialogue (next line or finishes current)
			return;
		}
	}
	if(bCanInteract) //Makes sure player must be able to interact to do so (prevents interacting with multiple things at the same time)
	{
		TArray<AActor*> OverlappingActors;
		InteractBox->GetOverlappingActors(OverlappingActors); //Gets all overlapping actors when interact is pressed
	
		AActor* Interactable = nullptr;
		float ClosestDist = FLT_MAX;
	
		for(AActor* InteractActor : OverlappingActors)
		{
			if(InteractActor->Implements<UInteractable>()) //Only actors that use interactable interface can be used
			{
				float Distance = FVector::Dist(InteractActor->GetActorLocation(), GetActorLocation());
				if (Distance < ClosestDist) //Checks and only keeps the actor that is closest to the player
				{
					ClosestDist = Distance;
					Interactable = InteractActor;
				}
			}
		}
		if(Interactable) //If it found an interactable it then executes its interaction
		{
			IInteractable::Execute_Interact(Interactable, this);
			bCanInteract = false;
			GetWorld()->GetTimerManager().SetTimer(InteractTimer, this, &APaperPlayer::ResetInteract, 0.5, false); //Interaction cooldown to prevent double interacting
		}
	}
	
}

void APaperPlayer::DialogueFinished()
{
	bInDialogue = false;
	FVector NewLocation = FollowCamera->GetActorLocation();
	NewLocation.Z += 30;
	FollowCamera->SetActorLocation(NewLocation);
}

void APaperPlayer::DialogueStarted()
{
	bInDialogue = true;
	FVector NewLocation = FollowCamera->GetActorLocation();
	NewLocation.Z -= DialogueOffset;
	FollowCamera->SetActorLocation(NewLocation);
	
}


void APaperPlayer::ResetInteract()
{
	bCanInteract = true;
}


void APaperPlayer::CheckInteractOverlap() //Checks if there are any overlapping actors that can currently be interacted with
{
	TArray<AActor*> OverlappingActors;
	InteractBox->GetOverlappingActors(OverlappingActors);
	for(AActor* HitActor : OverlappingActors)
	{
		if(HitActor->Implements<UInteractable>())
		{
			if(!bInDialogue)
			{
				PaperPlayerWidget->DisplayInteract(); //Only displays when not in dialogue as it would block the dialogue box
			}
			ANPC* NpcActor = Cast<ANPC>(HitActor);
			if(NpcActor)
			{
				NpcActor->ShowSpeechBubble(); //Checks if current actor is an npc and if so shows its speech bubble sprite
			}
			break;
		}
		PaperPlayerWidget->HideInteract();
	}
	GetWorld()->GetTimerManager().SetTimer(InteractOverlapTimer, this, &APaperPlayer::CheckInteractOverlap, 0.2, false); //Loops every 0.2 seconds. Acts similar to Tick but less frequent
}

void APaperPlayer::Dashing()
{
	PlayAudio(DashAudio);
	if(DashFlipbook)
	{
		FlipbookComponent->SetFlipbook(DashFlipbook);
	}
	if(CurrentMovementState != CharacterMovementState::Dash)
	{
		CurrentMovementState = CharacterMovementState::Dash;
		GetCharacterMovement()->BrakingFriction = 0;
		FVector ForwardDirection = GetVelocity();
		if(ForwardDirection.Z != 0)
		{
			ForwardDirection.Z = -180;	//Forces player to dash downwards when in the air
		}
		
		ForwardDirection.Normalize();
		LaunchCharacter(ForwardDirection * DashDistance, true, false);
		GetWorld()->GetTimerManager().SetTimer(DashTimer, this, &APaperPlayer::ResetMovementState, FlipbookComponent->GetFlipbookLength(), false);
	}
	
}


void APaperPlayer::ResetMovementState() //Resets player movement and friction values
{
	CurrentMovementState = CharacterMovementState::Neutral;
	GetCharacterMovement()->BrakingFriction = 2;
}


// Called every frame
void APaperPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

  
    if (!FollowCamera || !IsValid(FollowCamera)) //Only continues if follow camera isn't valid (searches for camera)
    {
      
        TArray<AActor*> CameraActors;
        UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), ACameraActor::StaticClass(), "FollowCamera", CameraActors);
        if (CameraActors.Num() > 0) 
        {
            FollowCamera = Cast<ACameraActor>(CameraActors[0]);
            if (FollowCamera)
            {
                CameraDefaultRotation = FollowCamera->GetActorRotation();
            }
        }
    }

    if (!MainPlayerController || !IsValid(MainPlayerController))
    {
        MainPlayerController = Cast<APlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
    }

    // Update camera only if both are valid
    if (FollowCamera && MainPlayerController)
    {
        if (bFollowCamera)
        {
            FVector PlayerLocation = GetActorLocation();
            FRotator PlayerRotation = GetActorRotation() + CameraOffsetRotation;
            FVector CameraLocation = PlayerLocation + PlayerRotation.RotateVector(CameraOffsetLocation);

            MainPlayerController->SetViewTargetWithBlend(FollowCamera, 0.1f);
            if (!bInDialogue)
            {
                FollowCamera->SetActorLocation(CameraLocation);
                FollowCamera->SetActorRotation(PlayerRotation);
            }
        }
    }

    // Pause menu handling
    if (PauseMenuWidget)
    {
        if (bInMainMenu)
        {
            if (PauseMenuWidget->IsInViewport())
            {
                PauseMenuWidget->SetRenderOpacity(0);
            }
        }
        else
        {
            if (!PauseMenuWidget->IsInViewport())
            {
                PauseMenuWidget->AddToViewport();
                SetPauseMenu();
            }
            else if (PauseMenuWidget->GetRenderOpacity() == 0)
            {
                PauseMenuWidget->SetRenderOpacity(1);
            }
        }
    }

 
    FVector Velocity = GetVelocity();


    if (Velocity.X == 0 && Velocity.Y == 0 && CurrentMovementState == CharacterMovementState::Neutral) //If player isnt moving idle anim begins
    {
        if (IdleFlipbook)
        {
            FlipbookComponent->SetFlipbook(IdleFlipbook);
        }
    }

    
    if (Velocity.Z < 0 && CurrentMovementState != CharacterMovementState::Dash) //Player is falling and not dashing so the fall anim begins
    {
        CurrentMovementState = CharacterMovementState::Jump;
        if (FallFlipbook)
        {
            FlipbookComponent->SetFlipbook(FallFlipbook);
        }
    }
    else if (Velocity.Z == 0 && CurrentMovementState == CharacterMovementState::Jump) //If velocity = 0 but state is jump they just landed
    {
        if (!bPlayerLanded)
        {
            PlayAudio(LandAudio);
            bPlayerLanded = true;
        }
        FlipbookComponent->SetFlipbook(LandFlipbook);
        landDelay += DeltaTime;
        if (landDelay >= 0.3f)
        {
            CurrentMovementState = CharacterMovementState::Neutral;
            landDelay = 0.f;
            bPlayerLanded = false;
        }
    }

}

void APaperPlayer::PauseGame() //Pauses game and updates cursor (necessary for levels with cursor changes)
{
	if(PauseMenuWidget && !PauseMenuWidget->bInPauseMenu) 
	{
		PauseMenuWidget->DisplayMenu();
		MainPlayerController->CurrentMouseCursor = EMouseCursor::Default;
	}
}

void APaperPlayer::DisplayControls()
{
	if(PauseMenuWidget && !PauseMenuWidget->bInPauseMenu)
	{
		PauseMenuWidget->DisplayControls();
	}
}

// Called to bind functionality to input
void APaperPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if(!EnhancedInputComponent){return;}
	if(MoveVertAction)
	{
		EnhancedInputComponent->BindAction(MoveVertAction, ETriggerEvent::Triggered, this, &APaperPlayer::MoveVert);
	}
	if(MoveDepthAction)
	{
		EnhancedInputComponent->BindAction(MoveDepthAction, ETriggerEvent::Triggered, this, &APaperPlayer::MoveDepth);
	}
	if(LookAction)
	{
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APaperPlayer::Look);
	}
	if(JumpAction)
	{
		EnhancedInputComponent->BindAction(JumpAction,ETriggerEvent::Started,this, &APaperPlayer::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APaperPlayer::StopJumping);
	}
	if(InteractAction)
	{
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &APaperPlayer::Interact);
	}
	if(DashInteraction)
	{
		EnhancedInputComponent->BindAction(DashInteraction, ETriggerEvent::Started, this, &APaperPlayer::Dashing);
	}
	if(PauseAction)
	{
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Completed, this, &APaperPlayer::PauseGame);
	}
	if(ControlsAction)
	{
		EnhancedInputComponent->BindAction(ControlsAction, ETriggerEvent::Completed, this, &APaperPlayer::DisplayControls);
	}


}

