// Fill out your copyright notice in the Description page of Project Settings.


#include "Pentacle.h"

/**
 * Basic Class for Pentacle and other actors that implement a one time animation upon having their function called
 */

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
	GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &APentacle::EndAnimation, Flipbook->GetFlipbookLength() - 0.1, false); //Flipbook length seems to usually be delayed in ending the animation so -0.1 prevents looping back to the start
}

void APentacle::EndAnimation()
{
	Flipbook->SetFlipbook(FinalFlipbook);
}

