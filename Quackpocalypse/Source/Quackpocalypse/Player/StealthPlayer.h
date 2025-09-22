// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperPlayer.h"
#include "Quackpocalypse/Enemy/GhostEnemy.h"
#include "Quackpocalypse/Widgets/PossessionWidget.h"
#include "StealthPlayer.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class PossessionState : uint8
{
	Neutral,
	Possessed,
	Protected
};

UCLASS()
class QUACKPOCALYPSE_API AStealthPlayer : public APaperPlayer
{
	GENERATED_BODY()

	virtual void MoveVert(const FInputActionValue& Value) override;
	virtual void MoveDepth(const FInputActionValue& Value) override;

	

public:	
	UPROPERTY(EditAnywhere)
	UInputAction* RevealAction;

	UPROPERTY(EditAnywhere)
	UInputAction* RightShakeAction;
	UPROPERTY(EditAnywhere)
	UInputAction* LeftShakeAction;
	UPROPERTY(EditAnywhere)
	UInputAction* PossessAction;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UPossessionWidget> PossessionWidgetClass;


	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* StealthFlipbook;

	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* PossessionFlipbook;
	
	UPossessionWidget* PossessionWidget;

	UPROPERTY(EditAnywhere)
	float MaxPossessionValue = 100.0f;

	float CurrentPossessionValue = 0;
	float MovementSpeed;

	PossessionState PlayerPossessionState = PossessionState::Neutral;

	void RevealPressed();
	void RevealReleased();
	void BeginPossession(AGhostEnemy* Enemy);
	void EndPossession();
	void ShakeRight();
	void ShakeLeft();
	void ResetProtection();
	virtual void BeginPlay() override;
	AGhostEnemy* PossessionEnemy;
	bool bLeftPressed = false;
	bool bRightPressed = false;
	int PossessionCounter = 0;

	bool bIsPossessed = false;
	bool bInCinematic = false;
	bool bRevealing = false;
	bool bGameOver = false;
	UPROPERTY(EditAnywhere)
	UFMODEvent* PossessionAudio;

	FTimerHandle ProtectionTimer;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaSeconds) override;
	void SetPauseMenu() override;
	virtual void Look(const FInputActionValue& Value) override;
};
