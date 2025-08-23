// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQBoss.h"

// Sets default values
ALordQBoss::ALordQBoss()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Body Flipbook"));
	
	TentacleOne = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Tentacle One"));
	TentacleTwo = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Tentacle Two"));
	TentacleThree = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Tentacle Three"));
	TentacleFour = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Tentacle Four"));
	TentacleFive = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Tentacle Five"));
	TentacleSix = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Tentacle Six"));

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

	if(BossWidgetClass)
	{
		BossUI = Cast<UBossBarWidget>(CreateWidget(GetWorld()->GetFirstPlayerController(), BossWidgetClass));
	}
	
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

