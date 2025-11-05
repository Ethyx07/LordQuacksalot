// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NPC.h"
#include "DirectorNPC.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API ADirectorNPC : public ANPC
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	bool bInLobby = false;

	virtual void SelectDialogue() override;
	virtual void EndDialogue() override;

	void EndCredits();

	UFUNCTION(BlueprintImplementableEvent)
	void Play(UFMODEvent* Event);

	UFUNCTION(BlueprintImplementableEvent)
	void Stop();
	

	UPROPERTY(EditAnywhere)
	UUserWidget* CreditWidget;

	UPROPERTY(EditAnywhere)
	UFMODEvent* CreditsMusicEvent;

	FTimerHandle CreditEndTimer;
	
};
