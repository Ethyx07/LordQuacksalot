// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Quackpocalypse/Interfaces/Interactable.h"
#include "PaperFlipbookComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Trophy.generated.h"

UCLASS()
class QUACKPOCALYPSE_API ATrophy : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATrophy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void Interact_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* FlipbookComponent;

	UPROPERTY(EditAnywhere)
	UCapsuleComponent* HitboxComponent;

	UPROPERTY(EditAnywhere)
	FString LevelKey;

	float RunningTime = 0.0f;

	UPROPERTY(EditAnywhere)
	float BobbingSpeed = 2.5f;

	UPROPERTY(EditAnywhere)
	float BobbingAmplitude = 10.0f;

	FVector InitialLocation;
	APaperPlayer* TargetPlayer;
};
