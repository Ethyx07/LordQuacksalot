// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperFlipbookComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "Quackpocalypse/Interfaces/Interactable.h"
#include "NPC.generated.h"


USTRUCT(BlueprintType)
struct FDialogueRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Index;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FString> Dialogue;
	
};



UCLASS()
class QUACKPOCALYPSE_API ANPC : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANPC();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual void NextLineIndex();

	void ShowSpeechBubble();
	void HideSpeechBubble();
	virtual void EndDialogue();
	void SelectDialogue();
	
	UPROPERTY(EditAnywhere, Category = "Flipbooks")
	UPaperFlipbookComponent* CharacterFlipbook;
	UPROPERTY(EditAnywhere, Category = "Flipbook")
	UPaperFlipbookComponent* DialogueFlipbook;
	UPROPERTY(EditAnywhere)
	UCapsuleComponent* CollisionBox;
	
	UPROPERTY(EditAnywhere)
	UDataTable* NPCDialogueTable;
	UPROPERTY(EditAnywhere)
	FString NPCName;
	
	TArray<FString> DialogueList;
	int DialogueIndex = 0;

	int InstanceIndex = 0;
	bool bTalking = false;

	UPROPERTY(EditAnywhere)
	FString DisplayName;

	UPROPERTY(EditAnywhere)
	TMap<FString, UPaperFlipbook*> FlipbookList;
	
	FTimerHandle NPCDialogueTimer;

	AActor* PlayerActor;

};
