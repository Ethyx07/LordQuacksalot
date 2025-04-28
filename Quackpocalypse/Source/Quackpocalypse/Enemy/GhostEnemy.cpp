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
	
}

// Called every frame
void AGhostEnemy::Tick(float DeltaTime) //If currently lerping checks if it is making it visible or hiding it
{
	Super::Tick(DeltaTime);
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
	Cast<AGhostEnemyController>(GetController())->BlackboardComponent->ClearValue("ChasePlayer");
	BecomeInvisible();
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
				Player->BeginPossession(this);	
			}
			
		}
	}
}

