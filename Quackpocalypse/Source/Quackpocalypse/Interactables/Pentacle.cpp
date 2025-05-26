// Fill out your copyright notice in the Description page of Project Settings.


#include "Pentacle.h"

// Sets default values
APentacle::APentacle()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Flipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Paper Flipbook"));
	RootComponent = Flipbook;

}

// Called when the game starts or when spawned
void APentacle::BeginPlay()
{
	Super::BeginPlay();
	Player = Cast<AStealthPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	
}

// Called every frame
void APentacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APentacle::StartAnimation()
{
	Flipbook->SetFlipbook(AnimationFlipbook);
	bGlowing = true;
	GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &APentacle::EndAnimation, Flipbook->GetFlipbookLength() - 0.1, false);
}

void APentacle::EndAnimation()
{
	Flipbook->SetFlipbook(FinalFlipbook);
	if(!Player)
	{
		Player = Cast<AStealthPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	}
	FVector TrophySpawnLocation = GetActorLocation();
	FRotator SpawnRotation = Player->FlipbookComponent->GetRelativeRotation();
	GetWorld()->SpawnActor(TrophyClass, &TrophySpawnLocation, &SpawnRotation);
}

