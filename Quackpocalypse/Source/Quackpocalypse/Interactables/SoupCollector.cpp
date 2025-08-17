// Fill out your copyright notice in the Description page of Project Settings.


#include "SoupCollector.h"

#include "Quackpocalypse/Player/PaperPlayer.h"


/**
 * The soup actor collected during the tutorial. Can later be refactored for other items that are added
 */
// Sets default values
ASoupCollector::ASoupCollector()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook Component"));
	HitboxComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hitbox Component"));

	RootComponent = FlipbookComponent;
	HitboxComponent->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ASoupCollector::BeginPlay()
{
	Super::BeginPlay();
	InitialLocation = GetActorLocation();
}

// Called every frame
void ASoupCollector::Tick(float DeltaTime) //Makes sure it always follows the player camera and bobs up and down
{
	Super::Tick(DeltaTime); 
	if(TargetPlayer != Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn()))
	{
		TargetPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	}
	if(TargetPlayer)
	{
		FlipbookComponent->SetRelativeRotation(TargetPlayer->FlipbookComponent->GetComponentRotation());
	}
	
	RunningTime += DeltaTime;
	float DeltaZ = FMath::Sin(RunningTime * BobbingSpeed) * BobbingAmplitude;
	FVector NewLocation = InitialLocation;
	NewLocation.Z += DeltaZ;

	SetActorLocation(NewLocation);
}

void ASoupCollector::Interact_Implementation(AActor* Interactor) //Implements interact interface to set player's boolean to true then destroys itself
{
	IInteractable::Interact_Implementation(Interactor);
	if(Cast<APaperPlayer>(Interactor))
	{
		Cast<APaperPlayer>(Interactor)->bHasSoup = true;
	}
	Destroy();
}

