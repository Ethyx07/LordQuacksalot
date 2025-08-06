// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostEnemyController.h"

#include "BehaviorTree/BlackboardComponent.h"

/**
 * AI Controller for the Ghost Enemies
 * The brains of the ghosts, allows for their chase and patrol actions
 */

AGhostEnemyController::AGhostEnemyController()
{
	PrimaryActorTick.bCanEverTick = true;
	SightConfiguration = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));
	SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception Component")));

	SightConfiguration->SightRadius = SightRadius;
	SightConfiguration->LoseSightRadius = LoseSightRadius;
	SightConfiguration->PeripheralVisionAngleDegrees = FieldOfView;
	SightConfiguration->SetMaxAge(SightAge);

	SightConfiguration->DetectionByAffiliation.bDetectEnemies = true;
	SightConfiguration->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfiguration->DetectionByAffiliation.bDetectNeutrals = true;

	GetPerceptionComponent()->SetDominantSense(*SightConfiguration->GetSenseImplementation());
	GetPerceptionComponent()->ConfigureSense(*SightConfiguration);
}

void AGhostEnemyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if(!AIBlackboard)
	{
		return;
	}
	if(!ensure(BehaviorTree))
	{
		return;
	}
	UseBlackboard(AIBlackboard, BlackboardComponent);
	RunBehaviorTree(BehaviorTree);
	Controlled = Cast<AGhostEnemy>(InPawn);
	SetNextPatrolPoint();
}

void AGhostEnemyController::BeginPlay()
{
	Super::BeginPlay();

	GetPerceptionComponent()->OnTargetPerceptionUpdated.AddDynamic(this, &AGhostEnemyController::OnSensesUpdated);

	
}

void AGhostEnemyController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if(TargetPlayer)
	{
		Controlled->PaperFlipbookComponent->SetRelativeRotation(TargetPlayer->FlipbookComponent->GetComponentRotation()); //Ensures enemy always faces camera as they are 2D
		if(TargetPlayer->PlayerPossessionState == PossessionState::Neutral) //Only chase unprotected player
		{
			if(BlackboardComponent->GetValueAsBool("ChasePlayer"))
			{
				BlackboardComponent->SetValueAsVector("PlayerPosition", TargetPlayer->GetActorLocation());
			}	
		}
		else
		{
			if(!Controlled->bIsPossessing) //If player is being possessed check if the enemy is possessing the player. If they arent then they return to patrol
			{
				BlackboardComponent->ClearValue("ChasePlayer");
				BlackboardComponent->ClearValue("PlayerPosition");
			}
			
		}
		
	}
	else
	{
		TargetPlayer = Cast<AStealthPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn()); //Casts for target player if none is found to prevent errors with nullpointers
		BlackboardComponent->ClearValue("ChasePlayer");
	}
}

void AGhostEnemyController::SetNextPatrolPoint() //Checks its list of patrol points and moves to the next in the list
{
	PatrolIndex += 1;
	if(PatrolIndex > Controlled->PatrolPath.Num() - 1)
	{
		PatrolIndex = 0;
	}
	FVector PatrolPoint = Controlled->PatrolPath[PatrolIndex];
	BlackboardComponent->SetValueAsVector("PatrolPoint", PatrolPoint);
}

void AGhostEnemyController::OnSensesUpdated(AActor* UpdatedActor, FAIStimulus Stimulus) //If player is spotted, allows for enemy to chase
{
	AStealthPlayer* SensedPlayer = Cast<AStealthPlayer>(UpdatedActor);
	UE_LOG(LogTemp, Warning, TEXT("Spotted actor"))
	if(SensedPlayer)
	{
		if(SensedPlayer->IsPlayerControlled())
		{
			if(Stimulus.WasSuccessfullySensed())
			{
				TargetPlayer = SensedPlayer;
				if(TargetPlayer->PlayerPossessionState == PossessionState::Neutral)
				{
					BlackboardComponent->SetValueAsBool("ChasePlayer", true);
					BlackboardComponent->SetValueAsVector("PlayerPosition", TargetPlayer->GetActorLocation());
				}
				else
				{
					BlackboardComponent->ClearValue("ChasePlayer");
				}
			}
			else
			{
				TargetPlayer = nullptr;
				BlackboardComponent->ClearValue("ChasePlayer");
			}
		}
	}
}
