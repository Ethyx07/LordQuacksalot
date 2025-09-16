// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Quackpocalypse/LogicManager/StealthLogicManager.h"
#include "Lever.generated.h"

UCLASS()
class QUACKPOCALYPSE_API ALever : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALever();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void Interact_Implementation(AActor* Interactor) override;
	void ResetLever();

	UFUNCTION(BlueprintImplementableEvent)
	void PlayClick();

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* LeverMesh;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* LeverHandle;
	
	UPROPERTY(EditAnywhere)
	AWorldLogicManager* LogicManager;

	bool bActivated = false;
	bool bAnimationFinished = false;
	bool bReseting = false;

	UPROPERTY(EditAnywhere)
	float Speed;

};
