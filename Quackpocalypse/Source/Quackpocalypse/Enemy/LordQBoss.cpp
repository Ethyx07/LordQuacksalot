// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQBoss.h"

#include "Kismet/GameplayStatics.h"

// Sets default values
ALordQBoss::ALordQBoss()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Body Flipbook"));
	
	TentacleOne = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle One"));
	TentacleTwo = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Two"));
	TentacleThree = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Three"));
	TentacleFour = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Four"));
	TentacleFive = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Five"));
	TentacleSix = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Six"));

	FlipbookComponent->SetupAttachment(RootComponent);
	TentacleOne->SetupAttachment(FlipbookComponent);
	TentacleTwo->SetupAttachment(FlipbookComponent);
	TentacleThree->SetupAttachment(FlipbookComponent);
	TentacleFour->SetupAttachment(FlipbookComponent);
	TentacleFive->SetupAttachment(FlipbookComponent);
	TentacleSix->SetupAttachment(FlipbookComponent);
}

// Called when the game starts or when spawned
void ALordQBoss::BeginPlay()
{
	Super::BeginPlay();
	TArray<UTentacleComponent*> Tentacles; //Creates the array that will be used to pair platforms to tentacles
	Tentacles.Add(TentacleOne);
	Tentacles.Add(TentacleTwo);
	Tentacles.Add(TentacleThree);
	Tentacles.Add(TentacleFour);
	Tentacles.Add(TentacleFive);
	Tentacles.Add(TentacleSix);

	if(BossWidgetClass) //Adds boss ui to player screen once spawned
	{
		BossUI = Cast<UBossBarWidget>(CreateWidget(GetWorld()->GetFirstPlayerController(), BossWidgetClass));
	}
	for(int i = 0; i < TentacleTargets.Num(); i++)
	{
		FPlatformTentaclePair& Pair = TentacleTargets[i];
		if(Pair.Platform)
		{
			Pair.Tentacle = Tentacles[i];
			UE_LOG(LogTemp, Warning, TEXT("%s, %s"), *Pair.Platform->GetName(), *Pair.Tentacle->GetName())
		}
	}
	//UGameplayStatics::PlayWorldCameraShake()
	
}

// Called every frame
void ALordQBoss::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

// Called to bind functionality to input
void ALordQBoss::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

