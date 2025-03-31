// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/Character.h"
#include "CowboyDuck.generated.h"

UCLASS()
class QUACKPOCALYPSE_API ACowboyDuck : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACowboyDuck();

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* EnemyFlipbook;

	UPROPERTY(EditAnywhere)
	UCapsuleComponent* CollisionComponent;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
