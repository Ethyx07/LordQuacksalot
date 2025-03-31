
// Fill out your copyright notice in the Description page of Project Settings.

#include "WesternPlayer.h"

#include "CrosshairWidget.h"
#include "EnhancedInputComponent.h"
#include "WestLogicManager.h"
#include "WorldInstance.h"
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
	
}

void AWesternPlayer::Tick(float DeltaSeconds)
{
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
	if(CurrentBounds)
	{
		FVector Origin;
		FVector BoxExtent;
		FVector NewLocation = GetActorLocation();

		CurrentBounds->GetActorBounds(false, Origin, BoxExtent);
		
		
		NewLocation.Y = FMath::Clamp(NewLocation.Y, Origin.Y - (BoxExtent.Y/2), Origin.Y + (BoxExtent.Y/2));
		NewLocation.X = FMath::Clamp(NewLocation.X, Origin.X - (BoxExtent.X/2), Origin.X + (BoxExtent.X/2));
		SetActorLocation(NewLocation);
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
}

void AWesternPlayer::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor)
{
	UE_LOG(LogTemp, Warning, TEXT("%s hit %s"), *FiredActor->GetName(), *HitActor->GetName())
}

void AWesternPlayer::ClearViewport()
{
	if(DialogueWidget)
	{
		DialogueWidget->RemoveFromParent();
	}
	if(CrosshairWidget)
	{
		CrosshairWidget->RemoveFromParent();
	}
}

void AWesternPlayer::SetAreaBounds(ATriggerBox* Bounds)
{
	CurrentBounds = Bounds;
}

void AWesternPlayer::Shoot()
{
	if(bCanFire)
	{
		GunFlipbook->SetFlipbook(ReloadFlipbook);
		bCanFire = false;
		APlayerController* PlayerController = Cast<APlayerController>(GetController());
		float MouseX, MouseY;
		PlayerController->GetMousePosition(MouseX, MouseY);

		FVector WorldLocation, WorldDirection;
		PlayerController->DeprojectScreenPositionToWorld(MouseX, MouseY, WorldLocation, WorldDirection);
	
		UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
		AWestLogicManager* LogicManager = Cast<AWestLogicManager>(WorldInstance->GetCurrentLogic());

		FVector CameraLocation = LogicManager->GetCurrentCameraPos();

		FVector StartLocation = WorldLocation;
		StartLocation.X = CameraLocation.X;
		FVector HitLocation = HitTarget(StartLocation, StartLocation + (WorldDirection * 10000.0f));
		if(!HitLocation.IsZero())
		{
			SpawnBullet(HitLocation);
			CurrentKills += 1;
			LogicManager->CheckWinCondition();
		}
		if(CrosshairWidget)
		{
			Cast<UCrosshairWidget>(CrosshairWidget)->PlayReloadAnimation();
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
	TempBullet->OwningActor = this;
	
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
	
	//DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red, false, 2.0, 0, 2.0);
	return HitResult.ImpactPoint;
}
