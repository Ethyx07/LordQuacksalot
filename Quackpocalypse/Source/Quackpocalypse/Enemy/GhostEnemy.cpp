// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostEnemy.h"

#include "GhostEnemyController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"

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
	SpriteColour = PaperFlipbookComponent->GetSpriteColor();
	Cast<AGhostEnemyController>(GetController())->Controlled = this;
	PlayerSight();
	
}

// Called every frame
void AGhostEnemy::Tick(float DeltaTime) //If currently lerping checks if it is making it visible or hiding it
{
	Super::Tick(DeltaTime);
	if(!GetVelocity().Equals(FVector::ZeroVector, 0.01f) && !bIsPossessing)
	{
			PaperFlipbookComponent->SetFlipbook(FlipbookList["Glide"]);
	}
	if(!bOpacityLerpComplete)
	{
		if(bIsVisible)
		{
			float NewOpacity = PaperFlipbookComponent->GetSpriteColor().A + (DeltaTime/AppearTimer); //Divides delta time by opacity time. Delta time is 1/fps so it reaches 1 in 1s. Opacity time increases this time
			if(NewOpacity < 1)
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
			if(NewOpacity > 0)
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

void AGhostEnemy::BecomeVisible()
{
	bOpacityLerpComplete = false;
	bIsVisible = true;
}

void AGhostEnemy::BecomeInvisible()
{
	bOpacityLerpComplete = false;
	bIsVisible = false;
}

void AGhostEnemy::EndPossession()
{
	PaperFlipbookComponent->SetFlipbook(FlipbookList["Stun"]);
	GetWorld()->GetTimerManager().SetTimer(StunnedTimer, this, &AGhostEnemy::ResetPossession, PaperFlipbookComponent->GetFlipbookLength() - 0.1, false);
}

void AGhostEnemy::ResetPossession()
{
	Cast<AGhostEnemyController>(GetController())->BlackboardComponent->ClearValue("ChasePlayer");
	BecomeInvisible();
	bIsPossessing = false;
}

void AGhostEnemy::PlayerSight()
{
	float ClockwiseAngle = (SightFOV/2);
	float AnticlockwiseAngle = -1 * ClockwiseAngle;
	FVector MoveDirection = GetVelocity().GetSafeNormal();
	//UE_LOG(LogTemp, Warning, TEXT("%f %f"), AnticlockwiseAngle, ClockwiseAngle);
	for(float Angle = AnticlockwiseAngle; Angle <= ClockwiseAngle; Angle += 5)
	{
		UE_LOG(LogTemp, Warning, TEXT("%f"), Angle);
		FireRays(MoveDirection, Angle);
	}
	
	GetWorld()->GetTimerManager().SetTimer(SightUpdateTimer, this, &AGhostEnemy::PlayerSight, 0.5f, false);
}

void AGhostEnemy::FireRays(FVector MoveDirection, float Angle)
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
	if(OtherActor != this)
	{
		AStealthPlayer* Player = Cast<AStealthPlayer>(OtherActor);
		if(Player)
		{
			if(Player->PlayerPossessionState == PossessionState::Neutral)
			{
				BecomeVisible();
				PaperFlipbookComponent->SetFlipbook(FlipbookList["Grab"]);
				Player->BeginPossession(this);
				bIsPossessing = true;
			}
			
		}
	}
}

