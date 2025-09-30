// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Quackpocalypse/Widgets/DialogueWidget.h"
#include "GameFramework/Character.h"
#include "InputMappingContext.h"
#include "PaperFlipbookComponent.h"
#include "Camera/CameraComponent.h"
#include "PaperSpriteComponent.h"
#include "InputActionValue.h"
#include "FMODEvent.h"
#include "FMODBlueprintStatics.h"
#include "Components/BoxComponent.h"
#include "Quackpocalypse/Widgets/PaperPlayerWidget.h"
#include "Quackpocalypse/Widgets/PauseMenuWidget.h"
#include "PaperPlayer.generated.h"

UENUM(BlueprintType)
enum class CharacterMovementState : uint8
{
	Neutral,
	Jump,
	Dash
};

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

	/*UPROPERTY(EditAnywhere, Category = "Attachments") 
	USceneComponent* AttachmentComponent; 
	
	UPROPERTY(EditAnywhere, Category = "Attachments") 
	UPaperSpriteComponent* BadgeSprite; 
	
	UPROPERTY(EditAnywhere, Category = "Attachments")
	TMap<FString, UPaperSpriteComponent*> AttachmentList;  */
    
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

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* DashInteraction;
    
	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* IdleFlipbook;

	UPROPERTY(EditAnywhere, Category = "Animations")
	UPaperFlipbook* DashFlipbook;
    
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

	UPROPERTY(EditAnywhere)
	CharacterMovementState CurrentMovementState = CharacterMovementState::Neutral;

	UPROPERTY()
	UDialogueWidget* DialogueWidget;
	
	bool bIsFlipped = false;

	UPROPERTY(EditAnywhere, Category = "Movement")
	bool bIsJumping = false;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float DashDistance = 6000;

	UPROPERTY(EditAnywhere, Category = "Dialogue")
	float DialogueOffset = 50;
	
	bool bFollowCamera = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bInMainMenu = false;
	float landDelay = 0;
	ACameraActor* FollowCamera;
    FRotator CameraDefaultRotation;
    FRotator PlayerDefaultRotation;
	FTimerHandle InteractTimer;

	APlayerController* MainPlayerController;

	//Not in UML
	bool bCanInteract = true;
	void ResetInteract();
	virtual void CheckInteractOverlap();
	
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UPaperPlayerWidget> PaperPlayerClass;
	UPaperPlayerWidget* PaperPlayerWidget;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void MoveDepth(const FInputActionValue& Value);
    virtual void MoveVert(const FInputActionValue& Value);
    virtual void Look(const FInputActionValue& Value);
	void Jump() override;
	void StopJumping() override;
	virtual void Interact();
	void Dashing();
	void ResetMovementState();
	
	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UFUNCTION(BlueprintImplementableEvent)
	void ClearViewport();

	//Not in UML
	FTimerHandle DashTimer;
	FTimerHandle InteractOverlapTimer;
	
	UFUNCTION(BlueprintImplementableEvent)
	void PlayAudio(UFMODEvent* Event);

	UFUNCTION(BlueprintImplementableEvent)
	void StopAudio(UFMODEvent* Event);

	virtual void SetPauseMenu();

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UPauseMenuWidget> PauseMenuClass;

	UPauseMenuWidget* PauseMenuWidget;

	UPROPERTY(EditAnywhere, Category = "SFX")
	UFMODEvent* JumpAudio;
	UPROPERTY(EditAnywhere, Category = "SFX")
	UFMODEvent* FallAudio;
	UPROPERTY(EditAnywhere, Category = "SFX")
	UFMODEvent* LandAudio;
	UPROPERTY(EditAnywhere, Category = "SFX")
	UFMODEvent* WalkAudio;
	UPROPERTY(EditAnywhere, Category = "SFX")
	UFMODEvent* DashAudio;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* PauseAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ControlsAction;

	void PauseGame();
	void DisplayControls();
	virtual void DialogueFinished();
	virtual void DialogueStarted();
	bool bPlayerLanded = false;
	bool bInDialogue = false;
	bool bHasSoup = false;
    
};
