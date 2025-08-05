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
#include "Quackpocalypse/NPCs/NPC.h"

// Sets default values
APaperPlayer::APaperPlayer()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	FlipbookComponent->SetupAttachment(RootComponent);

	InteractBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Interact Box"));
	InteractBox->SetupAttachment(FlipbookComponent);

	/*AttachmentComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Attachment Component")); 
	AttachmentComponent->SetupAttachment(FlipbookComponent);
	
	BadgeSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Badge Sprite"));
	BadgeSprite->SetupAttachment(AttachmentComponent);

	BadgeSprite->SetVisibility(false);

	AttachmentList.Add("West", BadgeSprite);*/
	
	GetCharacterMovement()->bOrientRotationToMovement = false;

}


// Called when the game starts or when spawned
void APaperPlayer::BeginPlay()
{
	Super::BeginPlay();
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	
	RotationModifier = WorldInstance->RotationMultiplier;
	/*UWorldInstance* CurrentWorld = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	for( TPair<FString, bool> LevelStatus : CurrentWorld->CompletedLevels)
	{
		FString LevelKey = LevelStatus.Key;
		bool bIsComplete = LevelStatus.Value;
		if(AttachmentList.Contains(LevelKey))
		{
			AttachmentList[LevelKey]->SetVisibility(bIsComplete);
		}
	}*/
	ClearViewport();
	TArray<AActor*> CameraActor;
	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), ACameraActor::StaticClass(), "FollowCamera", CameraActor);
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
	MainPlayerController->CurrentMouseCursor = EMouseCursor::Default;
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
			}
		
		}
		if(PaperPlayerClass)
		{
			PaperPlayerWidget = CreateWidget<UPaperPlayerWidget>(MainPlayerController, PaperPlayerClass);
			if(PaperPlayerWidget)
			{
				PaperPlayerWidget->AddToViewport();
				CheckInteractOverlap();
			}
			if(PauseMenuClass)
			{
				PauseMenuWidget = CreateWidget<UPauseMenuWidget>(MainPlayerController, PauseMenuClass);
				if(PauseMenuWidget)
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
	PauseMenuWidget->SetControlsDisplay("Paper");
}



void APaperPlayer::MoveDepth(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if(!MovementVector.IsNearlyZero())
	{
		FVector MoveDirection = (MovementVector.Y * GetActorRightVector() + MovementVector.X * GetActorForwardVector());

		MoveDirection.Z = 0.0f;
		AddMovementInput(MoveDirection);

		if(WalkFlipbook && CurrentMovementState == CharacterMovementState::Neutral) //Walk anim only used when not jumping
		{
		
			FlipbookComponent->SetFlipbook(WalkFlipbook);
		}
	}
}

void APaperPlayer::MoveVert(const FInputActionValue& Value)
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
	if(WalkFlipbook && CurrentMovementState == CharacterMovementState::Neutral)
	{
		FlipbookComponent->SetFlipbook(WalkFlipbook);
	}
}

void APaperPlayer::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X/RotationModifier);
	}
}

void APaperPlayer::Jump()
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
	if(bInDialogue)
	{
		if(DialogueWidget)
		{
			DialogueWidget->NextState();
			return;
		}
	}
	if(bCanInteract)
	{
		TArray<AActor*> OverlappingActors;
		InteractBox->GetOverlappingActors(OverlappingActors);
	
		AActor* Interactable = nullptr;
		float ClosestDist = FLT_MAX;
	
		for(AActor* InteractActor : OverlappingActors)
		{
			if(InteractActor->Implements<UInteractable>())
			{
				float Distance = FVector::Dist(InteractActor->GetActorLocation(), GetActorLocation());
				if (Distance < ClosestDist)
				{
					ClosestDist = Distance;
					Interactable = InteractActor;
				}
			}
		}
		if(Interactable)
		{
			IInteractable::Execute_Interact(Interactable, this);
			bCanInteract = false;
			GetWorld()->GetTimerManager().SetTimer(InteractTimer, this, &APaperPlayer::ResetInteract, 0.5, false);
		}
	}
	
}

void APaperPlayer::DialogueFinished()
{
	bInDialogue = false;
}

void APaperPlayer::DialogueStarted()
{
	bInDialogue = true;
}


void APaperPlayer::ResetInteract()
{
	bCanInteract = true;
}

void APaperPlayer::CheckInteractOverlap()
{
	TArray<AActor*> OverlappingActors;
	InteractBox->GetOverlappingActors(OverlappingActors);
	for(AActor* HitActor : OverlappingActors)
	{
		if(HitActor->Implements<UInteractable>())
		{
			if(!bInDialogue)
			{
				PaperPlayerWidget->DisplayInteract();
			}
			ANPC* NpcActor = Cast<ANPC>(HitActor);
			if(NpcActor)
			{
				NpcActor->ShowSpeechBubble();
			}
			break;
		}
		PaperPlayerWidget->HideInteract();
	}
	GetWorld()->GetTimerManager().SetTimer(InteractOverlapTimer, this, &APaperPlayer::CheckInteractOverlap, 0.2, false);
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
		ForwardDirection.Z = 0;
		ForwardDirection.Normalize();
		LaunchCharacter(ForwardDirection * DashDistance, true, false);
		GetWorld()->GetTimerManager().SetTimer(DashTimer, this, &APaperPlayer::ResetMovementState, FlipbookComponent->GetFlipbookLength(), false);
	}
	
}

void APaperPlayer::ResetMovementState()
{
	CurrentMovementState = CharacterMovementState::Neutral;
	GetCharacterMovement()->BrakingFriction = 2;
}


// Called every frame
void APaperPlayer::Tick(float DeltaTime)
{
	
	Super::Tick(DeltaTime);
	if(bInMainMenu)
	{
		if(PauseMenuWidget)
		{
			PauseMenuWidget->SetRenderOpacity(0);
		}
	}
	else
	{
		if(PauseMenuWidget)
		{
			if(PauseMenuWidget->GetRenderOpacity() == 0)
			{
				PauseMenuWidget->SetRenderOpacity(1);
			}
		}
	}
	if(bFollowCamera && IsValid(FollowCamera))
	{
		FVector PlayerLocation = GetActorLocation();
		FRotator PlayerRotation = GetActorRotation();
		//FVector CameraLocation = FVector(PlayerLocation.X + CameraOffsetLocation.X, PlayerLocation.Y +CameraOffsetLocation.Y, CameraOffsetLocation.Z);
		FVector CameraLocation = PlayerLocation + PlayerRotation.RotateVector(CameraOffsetLocation);
		if(IsValid(FollowCamera))
		{
			MainPlayerController->SetViewTargetWithBlend(FollowCamera, 0.1f);
			FollowCamera->SetActorLocation(CameraLocation);
			FollowCamera->SetActorRotation(PlayerRotation);
		}
		
	}
	else if(!IsValid(FollowCamera) || !FollowCamera)
	{
		TArray<AActor*> CameraActor;
		UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), ACameraActor::StaticClass(), "FollowCamera", CameraActor);
		if(CameraActor.Num() > 0)
		{
			FollowCamera = Cast<ACameraActor>(CameraActor[0]);
			CameraDefaultRotation = FollowCamera->GetActorRotation();
		}
	}
	
	if(GetVelocity().X == 0 && GetVelocity().Y == 0 && CurrentMovementState  == CharacterMovementState::Neutral)
	{
		if(IdleFlipbook)
		{
			FlipbookComponent->SetFlipbook(IdleFlipbook);
		}
	}
	if(GetVelocity().Z < 0 && CurrentMovementState != CharacterMovementState::Dash) //Checks if player is falling and plays falling portion of animation
	{
		CurrentMovementState = CharacterMovementState::Jump;
		if(FallFlipbook)
		{
			FlipbookComponent->SetFlipbook(FallFlipbook);
		}
	}
	else if(GetVelocity().Z == 0 && CurrentMovementState == CharacterMovementState::Jump) //Only plays if player has jumped or had been falling and landed
	{
		if(!bPlayerLanded)
		{
			PlayAudio(LandAudio);
			bPlayerLanded = true;
		}
		FlipbookComponent->SetFlipbook(LandFlipbook);
		landDelay += DeltaTime; //Using 0.3 because the land is 3 frames at 10fps and 1 of the frames is 2 frames long (0.4 total)
		if(landDelay >= 0.3)
		{
			CurrentMovementState = CharacterMovementState::Neutral;
			landDelay = 0;
			bPlayerLanded = false;
		}
	}

}

void APaperPlayer::PauseGame()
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

