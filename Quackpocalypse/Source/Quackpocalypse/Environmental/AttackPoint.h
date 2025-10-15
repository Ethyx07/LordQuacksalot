// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "AttackPoint.generated.h"

UCLASS()
class QUACKPOCALYPSE_API AAttackPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAttackPoint();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* FlipbookComponent;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* EyeComponent;

	UPROPERTY(EditAnywhere)
	UBoxComponent* BoxCollision;

	UPROPERTY(EditAnywhere)
	TMap<FString, UPaperFlipbook*> FlipbookMap;

	FTimerHandle AttackTimer;
	FTimerHandle CooldownTimer;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* MaterialInterface;

	UMaterialInstanceDynamic* BackgroundMaterial;
	
	UFUNCTION()
	void OnComponentOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool
	bFromSweep, const FHitResult& SweepResult);

	void CheckOverlap();

	void StartAttack();
	void Attack();
	void ResetAttack();
	void ClearFlipbook();
};


