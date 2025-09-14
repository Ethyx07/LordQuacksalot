// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/Character.h"
#include "GhostEnemy.generated.h"

UCLASS()
class QUACKPOCALYPSE_API AGhostEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGhostEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void BecomeVisible();
	void BecomeInvisible();

	bool bIsVisible = false;
	bool bOpacityLerpComplete = true;
	bool bIsPossessing = false;
	bool bFriendly = false;

	UPROPERTY(EditAnywhere)
	float DisappearTimer = 2.5f;

	UPROPERTY(EditAnywhere)
	float AppearTimer = 2.5f;

	FLinearColor SpriteColour;

	FTimerHandle StunnedTimer;
	FTimerHandle SightUpdateTimer;

	UPROPERTY(EditAnywhere, Category = "Body")
	UPaperFlipbookComponent* PaperFlipbookComponent;

	UPROPERTY(EditAnywhere, Category = "Patrol Path")
	TArray<FVector> PatrolPath;

	UPROPERTY(EditAnywhere)
	TMap<FString, UPaperFlipbook*> FlipbookList;

	UPROPERTY(EditAnywhere, Category = "Sight")
	float SightFOV = 90;
	
	void EndPossession();
	void ResetPossession();
	void PlayerSight();
	void FireRays(FVector MoveDirection, float Angle);
	
	
	UFUNCTION()
	void OnGhostOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool
	bFromSweep, const FHitResult& SweepResult);

};
