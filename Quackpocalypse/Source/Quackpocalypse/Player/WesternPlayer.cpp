
// Fill out your copyright notice in the Description page of Project Settings.

#include "WesternPlayer.h"

#include "Quackpocalypse/Widgets/CrosshairWidget.h"
#include "EnhancedInputComponent.h"
#include "Quackpocalypse/LogicManager/WestLogicManager.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Blueprint/UserWidget.h"
#include "Animation/WidgetAnimation.h"
#include "Kismet/GameplayStatics.h"

/*
 * Child class of Paper Player used for the Western Level and for Shooting Mechanics
 */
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
	
	
	SetPauseMenu(); //Sets pause menu controls to show the western player controls
}

void AWesternPlayer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if(IsValid(PauseMenuWidget))
	{
		if(!bCrosshairReturned && !PauseMenuWidget->bInPauseMenu)
		{
			bCrosshairReturned = true;
			if(IsValid(MainPlayerController))
			{
				MainPlayerController->CurrentMouseCursor = EMouseCursor::None;
			}
			
		}
		else if(PauseMenuWidget->bInPauseMenu)
		{
			MainPlayerController->CurrentMouseCursor = EMouseCursor::Default;
		}
	}
	if(CurrentMovementState != CharacterMovementState::Neutral)
	{
		GunFlipbook->SetVisibility(false);
	}
	else
	{
		GunFlipbook->SetVisibility(true);
	}
	if (bFollowCamera && IsValid(FollowCamera) && IsValid(MainPlayerController))
	{
		FVector PlayerLocation = GetActorLocation();
		FRotator PlayerRotation = GetActorRotation();
		FVector CameraLocation = PlayerLocation + PlayerRotation.RotateVector(CameraOffsetLocation);

		MainPlayerController->SetViewTargetWithBlend(FollowCamera, 0.1f);

		if (!bInDialogue)
		{
			FollowCamera->SetActorLocation(CameraLocation);
			FollowCamera->SetActorRotation(PlayerRotation);
		}
	}
	else
	{
		// Try to find a valid camera if missing
		TArray<AActor*> CameraActor;
		UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), ACameraActor::StaticClass(), "FollowCamera", CameraActor);
		if (CameraActor.Num() > 0)
		{
			FollowCamera = Cast<ACameraActor>(CameraActor[0]);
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
	if(CurrentMovementState != CharacterMovementState::Dash) //Damage not dealt if player is dashing
	{
		PlayerHealth -= 1;
		PlayerDataWidget->UpdateHealth(PlayerHealth);
		if(PlayerHealth <= 0)
		{
			UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
			AWestLogicManager* WestLogic = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());
			WestLogic->OnLevelEnd(); //Calls level end which does cleanup before the player is returned to lobby
			WorldInstance->SetCurrentWorldLogic("Lobby", true);
		}
	}
	
}

void AWesternPlayer::MoveDepth(const FInputActionValue& Value)
{
	Super::MoveDepth(Value);
}

void AWesternPlayer::MoveVert(const FInputActionValue& Value)
{
	Super::MoveVert(Value);
}


void AWesternPlayer::Shoot()
{
	if(bCanFire) //Prevents shooting when unable to
	{
		if(CurrentBulletCount > 0) //Shoot mechanic requires bullets. If no bullets it forces a reload
		{
			PlayerDataWidget->UpdateAmmo(MaxBulletCount - CurrentBulletCount);
			CurrentBulletCount -= 1;
			PlayShootAudio();
			
			bCanFire = false; //Updates to false to give a cooldown
			APlayerController* PlayerController = Cast<APlayerController>(GetController());
			float MouseX, MouseY;
			PlayerController->GetMousePosition(MouseX, MouseY); //Gets the mouse position on the 2d screen

			FVector WorldLocation, WorldDirection;
			PlayerController->DeprojectScreenPositionToWorld(MouseX, MouseY, WorldLocation, WorldDirection); //Projects the 2d position into the 3D environment and the direction it is in
			
			FVector CameraLocation = FollowCamera->GetActorLocation();

			FVector StartLocation = CameraLocation;
			StartLocation.X = CameraLocation.X;
			FVector HitLocation = HitTarget(StartLocation, StartLocation + (WorldDirection * 10000.0f));
			if(!HitLocation.IsZero()) //HitLocation only returns Zero if nothing viable is hit.
			{
				SpawnBullet(HitLocation);
				
				if(CrosshairWidget) //Only shoots when player hits something
				{
					Cast<UCrosshairWidget>(CrosshairWidget)->PlayReloadAnimation();
				}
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
	FVector TargetDirection = HitLocation -  GunFlipbook->GetComponentLocation(); //Creates vector from player in the direction of the enemy
	FVector SpawnLocation = GunFlipbook->GetComponentLocation();
	FRotator SpawnRotation = FRotator(0,0,0);
	TargetDirection.Normalize();
	ABulletProjectile* TempBullet = Cast<ABulletProjectile>(GetWorld()->SpawnActor(BulletClass, &SpawnLocation, &SpawnRotation));
	TempBullet->MovementDirection = TargetDirection;
	if(IsValid(this) && !IsPendingKillPending()) //Prevents issue where player would shoot while being deleted, leading to owningActor being a nullptr. This prevents that
	{
		TempBullet->OwningActor = this;
		TempBullet->FlipbookComponent->SetRelativeRotation(FlipbookComponent->GetRelativeRotation());
	}
	
	
}


FVector AWesternPlayer::HitTarget(FVector StartLocation, FVector EndLocation) //Checks what has been hit by the ray, returning the point that it has been hit at
{
	TArray<FHitResult> HitResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceMultiByChannel( //Multi because it ensures that if the camera is clipping it can still check multiple hits
	  HitResults,
	  StartLocation,
	  EndLocation,
	  ECC_Visibility, // The custom channel just for this trace
	  QueryParams
  );
	
	//DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, 2.0, 0, 2.0);
	if(bHit) //Only runs if something is hit to prevent error from HitResults[0]
	{
		for(FHitResult Hits : HitResults) //Loops through list from first hit to last
			{
			if (Hits.GetActor()->ActorHasTag(FName("EnemyDuck"))) //If any of the hits are an enemy duck, returns their impact point (if it hits 2 or more enemies it takes the first one hit)
				{
				return Hits.ImpactPoint;
				}
			}
		return HitResults[0].ImpactPoint; //If their is no enemy hit then it fires at the first object it hit
	}
	return FVector::Zero();
	
}

void AWesternPlayer::Reload()
{
	if(CurrentBulletCount != MaxBulletCount) //Only allowed to reload if missing at least 1 bullet
	{
		PlayAudio(ReloadAudio);
		GunFlipbook->SetFlipbook(ReloadFlipbook);
		CurrentBulletCount = 0; //Sets it to 0 as once you start reloading you cant shoot and bullet count becomes 0
		PlayerDataWidget->ClearAmmo();
		bCanFire = false;
		GetWorld()->GetTimerManager().SetTimer(ReloadTimer, this,  &AWesternPlayer::FinishReload, GunFlipbook->GetFlipbookLength(), false);
	}
}

void AWesternPlayer::FinishReload()
{
	bCanFire = true;
	CurrentBulletCount = MaxBulletCount;
	GunFlipbook->SetFlipbook(DefaultGunFlipbook);
	PlayerDataWidget->ReloadAmmo(); //Sets all bullet images to visible again
}

void AWesternPlayer::Interact()
{
	if(PlayerDataWidget)
	{
		PlayerDataWidget->RemoveFromParent(); //Hides it when dialogue begins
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
		float Sens = Cast<UWorldInstance>(GetWorld()->GetGameInstance())->RotationMultiplier;
		PauseMenuWidget->SetControlsDisplay("West"); //Sets the controls for the pause menu to display from the "West" Row of the data table
		PauseMenuWidget->SetSensitivityBar(Sens); //Updates sensitivity bar from its default value to current sensitivity
	}
	else
	{
		PauseMenuWidget = CreateWidget<UPauseMenuWidget>(MainPlayerController, PauseMenuClass);
		PauseMenuWidget->AddToViewport(); //Ensures that the widget is added to player viewport
		SetPauseMenu();
	}
		
}


