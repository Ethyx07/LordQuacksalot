
// Fill out your copyright notice in the Description page of Project Settings.

#include "WesternPlayer.h"

#include "Quackpocalypse/Widgets/CrosshairWidget.h"
#include "EnhancedInputComponent.h"
#include "Quackpocalypse/LogicManager/WestLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Blueprint/UserWidget.h"
#include "Animation/WidgetAnimation.h"
#include "Engine/TriggerBox.h"
#include "Kismet/GameplayStatics.h"


AWesternPlayer::AWesternPlayer() : Super()
{
	
	GunFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Gun"));
	GunFlipbook->SetupAttachment(FlipbookComponent);

}

void AWesternPlayer::BeginPlay()
{
	Super::BeginPlay();
	CurrentBulletCount = MaxBulletCount;
	MainPlayerController->bShowMouseCursor = true;
	MainPlayerController->CurrentMouseCursor = EMouseCursor::None; //Setting mouse cursor widget, needs to be custom widget for animations
	if(CrosshairClass)
	{
		CrosshairWidget = CreateWidget<UCrosshairWidget>(MainPlayerController, CrosshairClass);
		if(CrosshairWidget)
		{
			CrosshairWidget->AddToViewport();
			CrosshairWidget->Owner = this;
		}
		
	}
	if(PlayerDataClass)
	{
		PlayerDataWidget = CreateWidget<UPlayerDataWidget>(MainPlayerController, PlayerDataClass);
		if(PlayerDataWidget)
		{
			PlayerDataWidget->AddToViewport();
			PlayerDataWidget->SetHealth(PlayerHealth);
			PaperPlayerWidget->RemoveFromViewport();
			PaperPlayerWidget = PlayerDataWidget;
		}
	}
	

	SetPauseMenu();
}

void AWesternPlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if(FollowCamera)
	{
		UE_LOG(LogTemp, Warning, TEXT("WAH"))
	}
	if(PauseMenuWidget)
	{
		if(!bCrosshairReturned && !PauseMenuWidget->bInPauseMenu)
		{
			bCrosshairReturned = true;
			MainPlayerController->CurrentMouseCursor = EMouseCursor::None;
		}
		else if(PauseMenuWidget->bInPauseMenu)
		{
			MainPlayerController->CurrentMouseCursor = EMouseCursor::Default;
		}
	}
	if(GetVelocity().X == 0 && GetVelocity().Y == 0 && CurrentMovementState != CharacterMovementState::Jump)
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
		
		FlipbookComponent->SetFlipbook(LandFlipbook);
		landDelay += DeltaSeconds; //Using 0.3 because the land is 3 frames at 10fps and 1 of the frames is 2 frames long (0.4 total)
		if(landDelay >= 0.3)
		{
			CurrentMovementState = CharacterMovementState::Neutral;
			landDelay = 0;
		}
		}
}


void AWesternPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if(ShootAction)
	{
		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Completed, this, &AWesternPlayer::Shoot);
	}
	if(ReloadAction)
	{
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Completed, this, &AWesternPlayer::Reload);
	}
}

void AWesternPlayer::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	if(CurrentMovementState != CharacterMovementState::Dash)
	{
		PlayerHealth -= 1;
		PlayerDataWidget->UpdateHealth(PlayerHealth);
		if(PlayerHealth <= 0)
		{
			UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
			AWestLogicManager* WestLogic = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());
			WestLogic->OnLevelEnd();
			WorldInstance->SetCurrentWorldLogic("Lobby", true);
		}
	}
	
}

void AWesternPlayer::MoveDepth(const FInputActionValue& Value)
{
	if(bInFinalArea)
	{
		FVector2D MovementVector = Value.Get<FVector2D>();

		if(!MovementVector.IsNearlyZero())
		{
			
			FVector MoveDirection = (MovementVector.X * GetActorRightVector() + MovementVector.Y * GetActorForwardVector());

			MoveDirection.Z = 0.0f;
			AddMovementInput(MoveDirection);
		}
		if(WalkFlipbook && CurrentMovementState == CharacterMovementState::Neutral)
		{
			FlipbookComponent->SetFlipbook(WalkFlipbook);
		}
	}
	else
	{
		Super::MoveDepth(Value);	
	}
	
}

void AWesternPlayer::MoveVert(const FInputActionValue& Value)
{
	if(bInFinalArea)
	{
		FVector2D MovementVector = Value.Get<FVector2D>();

		if(!MovementVector.IsNearlyZero())
		{
			if (MovementVector.X > 0 && !bIsFlipped)
			{
				bIsFlipped = true;
				FlipbookComponent->SetRelativeRotation(PlayerDefaultRotation + FRotator(0,180,0));
			}
			else if(MovementVector.X < 0 && bIsFlipped)
			{
				bIsFlipped = false;
				FlipbookComponent->SetRelativeRotation(PlayerDefaultRotation);
			}
			FVector MoveDirection = (MovementVector.Y * GetActorRightVector() + MovementVector.X * GetActorForwardVector());

			MoveDirection.Z = 0.0f;
			AddMovementInput(-1 * MoveDirection);

			if(WalkFlipbook && CurrentMovementState == CharacterMovementState::Neutral) //Walk anim only used when not jumping
				{
		
				FlipbookComponent->SetFlipbook(WalkFlipbook);
				}
		}
	}
	else
	{
		Super::MoveVert(Value);
	}
}


void AWesternPlayer::Shoot()
{
	if(bCanFire)
	{
		if(CurrentBulletCount > 0)
		{
			PlayerDataWidget->UpdateAmmo(MaxBulletCount - CurrentBulletCount);
			CurrentBulletCount -= 1;
			PlayShootAudio();
			
			bCanFire = false;
			APlayerController* PlayerController = Cast<APlayerController>(GetController());
			float MouseX, MouseY;
			PlayerController->GetMousePosition(MouseX, MouseY);

			FVector WorldLocation, WorldDirection;
			PlayerController->DeprojectScreenPositionToWorld(MouseX, MouseY, WorldLocation, WorldDirection);
	
			UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
			AWestLogicManager* LogicManager = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());

			FVector CameraLocation = FollowCamera->GetActorLocation();

			FVector StartLocation = CameraLocation;
			StartLocation.X = CameraLocation.X;
			FVector HitLocation = HitTarget(StartLocation, StartLocation + (WorldDirection * 10000.0f));
			if(!HitLocation.IsZero())
			{
				SpawnBullet(HitLocation);
			}
			if(CrosshairWidget)
			{
				Cast<UCrosshairWidget>(CrosshairWidget)->PlayReloadAnimation();
			}
		}
		else
		{
			Reload();
		}
		
	}
	
	
}

void AWesternPlayer::SpawnBullet(FVector HitLocation)
{
	FVector TargetDirection = HitLocation -  GunFlipbook->GetComponentLocation();
	FVector SpawnLocation = GunFlipbook->GetComponentLocation();
	FRotator SpawnRotation = FRotator(0,0,0);
	TargetDirection.Normalize();
	ABulletProjectile* TempBullet = Cast<ABulletProjectile>(GetWorld()->SpawnActor(BulletClass, &SpawnLocation, &SpawnRotation));
	TempBullet->MovementDirection = TargetDirection;
	if(IsValid(this) && !IsPendingKillPending())
	{
		TempBullet->OwningActor = this;
		TempBullet->FlipbookComponent->SetRelativeRotation(FlipbookComponent->GetRelativeRotation());
	}
	
	
}


FVector AWesternPlayer::HitTarget(FVector StartLocation, FVector EndLocation)
{
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
	  HitResult,
	  StartLocation,
	  EndLocation,
	  ECC_Visibility, // Use visibility channel for hits
	  QueryParams
  );
	
	DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, 2.0, 0, 2.0);
	//UE_LOG(LogTemp, Warning, TEXT("%s"), *HitResult.GetActor()->GetName())
	return HitResult.ImpactPoint;
}

void AWesternPlayer::Reload()
{
	if(CurrentBulletCount != MaxBulletCount)
	{
		PlayAudio(ReloadAudio);
		GunFlipbook->SetFlipbook(ReloadFlipbook);
		CurrentBulletCount = 0;
		bCanFire = false;
		GetWorld()->GetTimerManager().SetTimer(ReloadTimer, this,  &AWesternPlayer::FinishReload, GunFlipbook->GetFlipbookLength(), false);
	}
}

void AWesternPlayer::FinishReload()
{
	bCanFire = true;
	CurrentBulletCount = MaxBulletCount;
	GunFlipbook->SetFlipbook(DefaultGunFlipbook);
	PlayerDataWidget->ReloadAmmo();
}

void AWesternPlayer::Interact()
{
	if(PlayerDataWidget)
	{
		PlayerDataWidget->RemoveFromParent();
		Super::Interact();
	}
	
}

void AWesternPlayer::DialogueFinished()
{

	Super::DialogueFinished();
	PlayerDataWidget->AddToViewport();
}

void AWesternPlayer::DialogueStarted()
{
	Super::DialogueStarted();
	PlayerDataWidget->RemoveFromParent();
}

void AWesternPlayer::CheckInteractOverlap()
{
	if(PlayerDataClass)
	{
		if(PlayerDataWidget)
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
				PlayerDataWidget->HideInteract();
			}
		}
	}
	
	GetWorld()->GetTimerManager().SetTimer(InteractTimer, this, &AWesternPlayer::CheckInteractOverlap, 0.2, false);
}

void AWesternPlayer::SetPauseMenu()
{
	if(PauseMenuWidget)
	{
		PauseMenuWidget->SetControlsDisplay("West");
	}
	else
	{
		PauseMenuWidget = CreateWidget<UPauseMenuWidget>(MainPlayerController, PauseMenuClass);
		PauseMenuWidget->AddToViewport();
		SetPauseMenu();
	}
		
}


