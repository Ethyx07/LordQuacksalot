// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Quackpocalypse/Enemy/CowboyDuckController.h"
#include "MoveToPlayer.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UMoveToPlayer : public UBTTaskNode
{
	GENERATED_BODY()

	UMoveToPlayer();
public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

private:
	FVector TargetLocation;
	ACowboyDuckController* MyController;
};


