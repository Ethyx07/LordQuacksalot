// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/Character.h"
#include "Quackpocalypse/Components/TentacleComponent.h"
#include "Quackpocalypse/Environmental/PlatformActor.h"
#include "Quackpocalypse/Widgets/BossBarWidget.h"
#include "LordQBoss.generated.h"


USTRUCT(BlueprintType)
struct FPlatformTentaclePair
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boss|Tentacles")
	APlatformActor* Platform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boss|Tentacles")
	UTentacleComponent* Tentacle;
};

UCLASS()
class QUACKPOCALYPSE_API ALordQBoss : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALordQBoss();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere)
	TArray<FPlatformTentaclePair> TentacleTargets;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBossBarWidget> BossWidgetClass;

	UBossBarWidget* BossUI;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* FlipbookComponent;
	
	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleOne;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleTwo;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleThree;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleFour;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleFive;

	UPROPERTY(EditAnywhere)
	UTentacleComponent* TentacleSix;

	FTimerHandle AttackTimer;

	APlatformActor* TargetPlatform;
	
	void SelectTarget();

};


