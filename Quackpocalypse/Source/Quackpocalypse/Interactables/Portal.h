// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "Quackpocalypse/Interfaces/Interactable.h"
#include "GameFramework/Actor.h"
#include "Portal.generated.h"

UCLASS()
class QUACKPOCALYPSE_API APortal : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APortal();
	
	UPROPERTY(EditAnywhere)
	FString LevelKey;

	UPROPERTY(EditAnywhere)
	bool bReturningToLobby = false;

	UPROPERTY(EditAnywhere)
	bool bAppearOnStart = true;

	bool bActive = false;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* PortalComponent;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* PosterFlipbook;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* MaterialInterface;

	UMaterialInstanceDynamic* PosterMaterial;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* FrameInstance;

	UMaterialInstanceDynamic* FrameMaterial;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void Interact_Implementation(AActor* Interactor) override;
	
	void BecomeVisible();

};
