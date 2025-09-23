<<<<<<< Updated upstream
// Fill out your copyright notice in the Description page of Project Settings.


#include "Rubble.h"

#include "ConveyerBelt.h"
#include "Quackpocalypse/Interfaces/Damageable.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

// Sets default values
ARubble::ARubble()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Rubble Mesh"));
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));
	RootComponent = Mesh;
	CollisionBox->SetupAttachment(Mesh);

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ARubble::OnBoxOverlap);
}

// Called when the game starts or when spawned
void ARubble::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARubble::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARubble::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(Cast<APaperPlayer>(OtherActor))
	{
		if(!bOnGround){
			IDamageable::Execute_DealDamage(Cast<APaperPlayer>(OtherActor), Cast<APaperPlayer>(OtherActor), this);
			Destroy();
		}
	}
	else if(Cast<AConveyerBelt>(OtherActor))
	{
		bOnGround = true;
		
	}
}

=======
// Fill out your copyright notice in the Description page of Project Settings.


#include "Rubble.h"

#include "ConveyerBelt.h"
#include "Quackpocalypse/Interfaces/Damageable.h"
#include "Quackpocalypse/Player/PaperPlayer.h"

// Sets default values
ARubble::ARubble()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Rubble Mesh"));
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));
	RootComponent = Mesh;
	CollisionBox->SetupAttachment(Mesh);

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ARubble::OnBoxOverlap);
}

// Called when the game starts or when spawned
void ARubble::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARubble::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARubble::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(Cast<APaperPlayer>(OtherActor))
	{
		if(!bOnGround){
			IDamageable::Execute_DealDamage(Cast<APaperPlayer>(OtherActor), Cast<APaperPlayer>(OtherActor), this);
			Destroy();
		}
	}
	else if(Cast<AConveyerBelt>(OtherActor))
	{
		bOnGround = true;
		
	}
}

>>>>>>> Stashed changes
