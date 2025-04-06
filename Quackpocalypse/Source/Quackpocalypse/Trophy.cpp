// Fill out your copyright notice in the Description page of Project Settings.


#include "Trophy.h"

#include "Kismet/GameplayStatics.h"
#include "WorldInstance.h"

// Sets default values
ATrophy::ATrophy()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook Component"));
	HitboxComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hitbox Component"));

	RootComponent = FlipbookComponent;
	HitboxComponent->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ATrophy::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATrophy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATrophy::Interact_Implementation(AActor* Interactor)
{
	IInteractable::Interact_Implementation(Interactor);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	WorldInstance->SetCurrentWorldLogic("Lobby", true);
	WorldInstance->CompletedLevels[LevelKey] = true;
	Destroy();
}

