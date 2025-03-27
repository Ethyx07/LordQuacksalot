// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DialogueWidget.h"
#include "GameFramework/Character.h"
#include "InputMappingContext.h"
#include "PaperFlipbookComponent.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "Components/BoxComponent.h"
#include "PaperPlayer.generated.h"

class UCameraComponent;
UCLASS()
class QUACKPOCALYPSE_API APaperPlayer : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APaperPlayer();

	UPROPERTY(VisibleAnywhere, Category = "Component", BlueprintReadWrite)
	UPaperFlipbookComponent* FlipbookComponent;

	UPROPERTY(EditAnywhere, Category = "Interact")
	UBoxComponent* InteractBox;
    
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* InputMap;
    
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveVertAction;
    	
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveDepthAction;
    	
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;
    
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction;
    
	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* IdleFlipbook;
    
	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* WalkFlipbook;
    	
	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* JumpFlipbook;
	
	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* FallFlipbook;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UPaperFlipbook* LandFlipbook;
    
	/*UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;*/
    
	UPROPERTY(EditAnywhere, Category = "Input")
	float RotationModifier;

	UPROPERTY(EditAnywhere, Category = "Camera")
	FVector CameraOffsetLocation;

	UPROPERTY(EditAnywhere, Category = "Camera")
	FRotator CameraOffsetRotation;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UDialogueWidget> DialogueClass;

	UPROPERTY()
	UDialogueWidget* DialogueWidget;
	
	bool bIsFlipped = false;

	UPROPERTY(EditAnywhere)
	bool bIsJumping = false;
	

	bool bFollowCamera = true;

	float landDelay = 0;
	ACameraActor* FollowCamera;
    FRotator CameraDefaultRotation;
    FRotator PlayerDefaultRotation;

	APlayerController* MainPlayerController;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	void MoveDepth(const FInputActionValue& Value);
    void MoveVert(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
	void Jump() override;
	void StopJumping() override;
	void Interact();
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void ClearViewport();
    
};
