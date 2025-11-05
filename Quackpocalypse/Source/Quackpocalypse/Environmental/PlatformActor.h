// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "PlatformActor.generated.h"

UCLASS()
class QUACKPOCALYPSE_API APlatformActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlatformActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void BeginAttack();
	void DealDamage();
	UFUNCTION(BlueprintImplementableEvent)
	void Play(UFMODEvent* Event);

	UFUNCTION()
	void OnOverlapEnter(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapExit(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* PlatformComponent;
	UPROPERTY(EditAnywhere)
	UCapsuleComponent* OverlapBox;
	
	UPROPERTY(EditAnywhere)
	UMaterialInterface* MaterialInterface;

	UPROPERTY(EditAnywhere)
	float AttackSpeed = 3.75f;

	UMaterialInstanceDynamic* PlatformMaterial;
	bool bAttackActive = false;
	bool bHasPlayer = false;

	UPROPERTY(EditAnywhere)
	UFMODEvent* TentacleEvent;

	float OpacityValue = 0;
	

};
