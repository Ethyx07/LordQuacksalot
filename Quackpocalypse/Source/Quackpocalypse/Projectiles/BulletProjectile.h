// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/Actor.h"
#include "BulletProjectile.generated.h"

UCLASS()
class QUACKPOCALYPSE_API ABulletProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABulletProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, Category = "Component", BlueprintReadWrite)
	UPaperFlipbookComponent* FlipbookComponent;

	UPROPERTY(EditAnywhere, Category = "Collision")
	UCapsuleComponent* CollisionBox;

	UPROPERTY(EditAnywhere)
	float MovementSpeed = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsAlive = true;

	bool bIsFlipped = false;
	
	UPROPERTY(EditAnywhere)
	bool bRotates = true;
	
	FVector MovementDirection;
	
	AActor* OwningActor;
	FTimerHandle Lifespan;
	
	UFUNCTION()
	void OnBulletOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool
	bFromSweep, const FHitResult& SweepResult);

	void EndLifespan();
	

};


