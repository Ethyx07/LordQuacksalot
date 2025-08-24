// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"
#include "TentacleComponent.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UTentacleComponent : public UPaperFlipbookComponent
{
	GENERATED_BODY()

public:
	UTentacleComponent();
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Hitbox;

	UFUNCTION()
	void OnHitboxOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
};
