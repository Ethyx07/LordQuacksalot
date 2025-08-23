// Fill out your copyright notice in the Description page of Project Settings.


#include "PlatformActor.h"

#include "Quackpocalypse/Player/PaperPlayer.h"

// Sets default values
APlatformActor::APlatformActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlatformComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Mesh"));
	OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Overlap Box"));

	PlatformComponent->SetupAttachment(RootComponent);
	OverlapBox->SetupAttachment(PlatformComponent);

	OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &APlatformActor::OnOverlapEnter);
	OverlapBox->OnComponentEndOverlap.AddDynamic(this, &APlatformActor::OnOverlapExit);
}

// Called when the game starts or when spawned
void APlatformActor::BeginPlay()
{
	Super::BeginPlay();
	if(MaterialInterface)
	{
		PlatformMaterial = UMaterialInstanceDynamic::Create(MaterialInterface, 0);
		if(PlatformMaterial) //Sets custom dynamic material. Will have its value dynamically changed when targeted for attack
		{
			PlatformComponent->SetMaterial( 0, PlatformMaterial);
			PlatformMaterial->SetScalarParameterValue("LerpOpacity", 0);
		}
	}
}

// Called every frame
void APlatformActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(bAttackActive && PlatformMaterial)
	{
		if(OpacityValue < 0.8)
		{
			OpacityValue += (DeltaTime/5);
			PlatformMaterial->SetScalarParameterValue("LerpOpacity", OpacityValue);
		}
		else
		{
			bAttackActive = false;
			OpacityValue = 0;
			PlatformMaterial->SetScalarParameterValue("LerpOpacity", OpacityValue);
		}
	}
	
}

void APlatformActor::BeginAttack()
{
	
}

void APlatformActor::OnOverlapEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(Cast<APaperPlayer>(OtherActor))
	{
		bAttackActive = true;
		UE_LOG(LogTemp, Warning, TEXT("%s: Player Here"), *GetName())
	}
}

void APlatformActor::OnOverlapExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if(Cast<APaperPlayer>(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: Player Gone"), *GetName())
	}
}




