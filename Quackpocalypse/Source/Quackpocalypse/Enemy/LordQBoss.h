// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "GameFramework/Character.h"
#include "Quackpocalypse/Environmental/PlatformActor.h"
#include "Quackpocalypse/Widgets/BossBarWidget.h"
#include "LordQBoss.generated.h"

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
	TMap<APlatformActor*, UPaperFlipbookComponent*> TargetList;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UBossBarWidget> BossWidgetClass;

	UBossBarWidget* BossUI;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* FlipbookComponent;
	
	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* TentacleOne;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* TentacleTwo;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* TentacleThree;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* TentacleFour;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* TentacleFive;

	UPROPERTY(EditAnywhere)
	UPaperFlipbookComponent* TentacleSix;

};
