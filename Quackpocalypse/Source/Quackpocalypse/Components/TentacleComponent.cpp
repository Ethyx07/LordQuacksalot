// Fill out your copyright notice in the Description page of Project Settings.


#include "TentacleComponent.h"

#include "Quackpocalypse/Environmental/PlatformActor.h"

UTentacleComponent::UTentacleComponent()
{
	Hitbox = CreateDefaultSubobject<UBoxComponent>(TEXT("Hitbox"));
	Hitbox->SetupAttachment(this);
	Hitbox->OnComponentBeginOverlap.AddDynamic(this, &UTentacleComponent::OnHitboxOverlap);
}

void UTentacleComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UTentacleComponent::OnHitboxOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(Cast<APlatformActor>(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("Hit Target"))
	}
}
