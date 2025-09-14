// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostEnemy.h"

#include "GhostEnemyController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"

/**
 * Actor class for all ghost enemies
 * Includes its invisibility and possession functionality as well as a custom vision function
 */

// Sets default values
AGhostEnemy::AGhostEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PaperFlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook Component"));
	PaperFlipbookComponent->SetupAttachment(RootComponent);
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AGhostEnemy::OnGhostOverlap);

}

// Called when the game starts or when spawned
void AGhostEnemy::BeginPlay()
{
	Super::BeginPlay();
	SpriteColour = PaperFlipbookComponent->GetSpriteColor(); //Gets the current set sprite colour as default, needed for when reversing invisibility
	Cast<AGhostEnemyController>(GetController())->Controlled = this;
	PlayerSight();
	
}

// Called every frame
void AGhostEnemy::Tick(float DeltaTime) //Controls the visibility of the ghosts. As player can release reveal button at any time it causes the lerp to stop on release
{
	Super::Tick(DeltaTime);
	if(!GetVelocity().Equals(FVector::ZeroVector, 0.01f) && !bIsPossessing)
	{
			PaperFlipbookComponent->SetFlipbook(FlipbookList["Glide"]);
	}
	if(!bOpacityLerpComplete) //Prevents alpha from reaching above 1 or below 0 and stops unnecessary code running
	{
		if(bIsVisible) //Alpha opacity increases if bIsVisible = true
		{
			float NewOpacity = PaperFlipbookComponent->GetSpriteColor().A + (DeltaTime/AppearTimer); //Divides delta time by opacity time. Delta time is 1/fps so it reaches 1 in 1s. Opacity time increases this time
			if(NewOpacity < 1) //Once opacity reaches 1 lerp is complete and no longer needed
			{
				PaperFlipbookComponent->SetSpriteColor(FLinearColor(SpriteColour.R, SpriteColour.G, SpriteColour.B, NewOpacity));
			}
			else
			{
				PaperFlipbookComponent->SetSpriteColor(FLinearColor(SpriteColour.R, SpriteColour.G, SpriteColour.B, 1));
				bOpacityLerpComplete = true;
			}
		}
		else
		{
			float NewOpacity = PaperFlipbookComponent->GetSpriteColor().A - (DeltaTime/DisappearTimer);
			if(NewOpacity > 0) //Decreases until it reaches 0 taking DisappearTimer seconds
			{
				PaperFlipbookComponent->SetSpriteColor(FLinearColor(SpriteColour.R, SpriteColour.G, SpriteColour.B, NewOpacity));
			}
			else
			{
				PaperFlipbookComponent->SetSpriteColor(FLinearColor(SpriteColour.R, SpriteColour.G, SpriteColour.B, 0));
				bOpacityLerpComplete = true;
			}
		}
	}

}

// Called to bind functionality to input
void AGhostEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AGhostEnemy::BecomeVisible() //Called when player begins to hold down reveal button
{
	bOpacityLerpComplete = false;
	bIsVisible = true;
}

void AGhostEnemy::BecomeInvisible() //Called on reveal button being released
{
	if(!bFriendly) //No longer turn invisible after becoming friendly
	{
		bOpacityLerpComplete = false;
		bIsVisible = false;
	}
	
}

void AGhostEnemy::EndPossession() //Called once player breaks free from possession
{
	PaperFlipbookComponent->SetFlipbook(FlipbookList["Stun"]);
	GetWorld()->GetTimerManager().SetTimer(StunnedTimer, this, &AGhostEnemy::ResetPossession, PaperFlipbookComponent->GetFlipbookLength() - 0.1, false);
}

void AGhostEnemy::ResetPossession() //After ghost returns from their stunned state this is called and they return to their patrolling behaviour
{
	Cast<AGhostEnemyController>(GetController())->BlackboardComponent->ClearValue("ChasePlayer");
	BecomeInvisible();
	bIsPossessing = false;
}

void AGhostEnemy::PlayerSight() //Custom sight function. Looks SightFOV/2 to the left of enemy and to the right, creating a SightFOV wide cone of vision
{
	if(!bFriendly) //Searching mechanic ends when enemy becomes friendly
	{
		float ClockwiseAngle = (SightFOV/2); 
		float AnticlockwiseAngle = -1 * ClockwiseAngle;
		FVector MoveDirection = GetVelocity().GetSafeNormal();
		for(float Angle = AnticlockwiseAngle; Angle <= ClockwiseAngle; Angle += 5) //Starts at furthest left and fires a ray every 5 degrees until it reaches the clockwise angle
			{
				FireRays(MoveDirection, Angle);
			}
	
		GetWorld()->GetTimerManager().SetTimer(SightUpdateTimer, this, &AGhostEnemy::PlayerSight, 0.5f, false); //Sight is updated every half second	
	}
	
}

void AGhostEnemy::FireRays(FVector MoveDirection, float Angle) //Fires a ray from the centre of the enemy but rotated by Angle degrees
{
	FRotator Rotation = FRotator(0, Angle, 0);
	MoveDirection = Rotation.RotateVector(MoveDirection);
	FVector Start = GetActorLocation();
	FVector End = Start + (MoveDirection * 500.0f);
	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
	  HitResult,
	  Start,
	  End,
	  ECC_Pawn, // Use visibility channel for hits
	  QueryParams
  );
	if(bHit)
	{
		AStealthPlayer* TargetPlayer = Cast<AStealthPlayer>(HitResult.GetActor());
		if(TargetPlayer)
		{
			Cast<AGhostEnemyController>(GetController())->BlackboardComponent->SetValueAsBool("ChasePlayer", true);
		}
	}
	//DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 2.0, 0, 2.0);
}

void AGhostEnemy::OnGhostOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                 UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(!bFriendly) //No more collision effect when enemies are no longer hostile
	{
		if(OtherActor != this)
		{
			AStealthPlayer* Player = Cast<AStealthPlayer>(OtherActor);
			if(Player)
			{
				if(Player->PlayerPossessionState == PossessionState::Neutral) //Ensures that only collisions that occur when player isnt already being possessed or protected
					{
					BecomeVisible();
					PaperFlipbookComponent->SetFlipbook(FlipbookList["Grab"]);
					Player->BeginPossession(this);
					bIsPossessing = true;
					}
			
			}
		}
	}
	
}

