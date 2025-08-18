// Fill out your copyright notice in the Description page of Project Settings.


#include "MoveToPlayer.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"

/**
 * Custom task that has the AI move towards the player. Used alongside the AI's custom sight function
 */

UMoveToPlayer::UMoveToPlayer()
{
	bNotifyTick = true;
}

EBTNodeResult::Type UMoveToPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBehaviorTreeComponent* Component = &OwnerComp;

	if(!Component)
	{
		return EBTNodeResult::Failed;
	}
	MyController = Cast<ACowboyDuckController>(Component->GetOwner());
	if(!MyController)
	{
		return EBTNodeResult::Failed;
	}
	UBlackboardComponent* BlackboardComp = MyController->BlackboardComponent;
	if(!BlackboardComp)
	{
		return EBTNodeResult::Failed;
	}
	TargetLocation = MyController->BlackboardComponent->GetValueAsVector("PlayerPosition");
	
	return EBTNodeResult::InProgress;
}

void UMoveToPlayer::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	
	UBehaviorTreeComponent* Component = &OwnerComp;
	if(!Component)
	{
		return;
	}
	if(!MyController)
	{
		return;
	}
	TargetLocation = MyController->BlackboardComponent->GetValueAsVector("PlayerPosition");
	APawn* AIPawn = MyController->GetPawn();
	if(!AIPawn)
	{
		return;
	}
	
	FVector CurrentLocation = AIPawn->GetActorLocation();
	FVector Direction = (TargetLocation - CurrentLocation).GetSafeNormal();
	float Speed = 50.0f;

	FVector NewLocation = CurrentLocation + Direction * Speed * DeltaSeconds;
	AIPawn->SetActorLocation(NewLocation);
	
	if (FVector::Dist(CurrentLocation, TargetLocation) < 150.0f) // Stop when close enough
		{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		}
}