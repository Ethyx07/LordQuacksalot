// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "Trophy.h"
#include "GameFramework/Actor.h"
#include "Quackpocalypse/Player/StealthPlayer.h"
#include "Pentacle.generated.h"

UCLASS()
class QUACKPOCALYPSE_API APentacle : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APentacle();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPaperFlipbookComponent* Flipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* AnimationFlipbook;

	UPROPERTY(EditAnywhere)
	UPaperFlipbook* FinalFlipbook;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATrophy> TrophyClass;

	void StartAnimation();
	void EndAnimation();

	AStealthPlayer* Player;

	UPROPERTY(BlueprintReadWrite)
	bool bGlowing = false;

	FTimerHandle AnimationTimer;
	
};
