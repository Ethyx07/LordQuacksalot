// Fill out your copyright notice in the Description page of Project Settings.


#include "Trophy.h"

#include "Kismet/GameplayStatics.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"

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
	InitialLocation = GetActorLocation();
	TargetPlayer = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	
}

// Called every frame
void ATrophy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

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

void ATrophy::Interact_Implementation(AActor* Interactor)
{
	IInteractable::Interact_Implementation(Interactor);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	WorldInstance->CompletedLevels[LevelKey] = true;
	WorldInstance->SetCurrentWorldLogic("Lobby", true);
	Destroy();
}

