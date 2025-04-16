// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "UpdatePatrolLocation.generated.h"

/**
 * 
 */
UCLASS()
class QUACKPOCALYPSE_API UUpdatePatrolLocation : public UBTService
{
	GENERATED_BODY()

public:
	UUpdatePatrolLocation();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	
};
