// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQBoss.h"

#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
/*
 * The class used for the final boss fight. Includes custom attacks and actions dependent on the stage the player is at
 */
class ABossLogicManager;
// Sets default values
ALordQBoss::ALordQBoss()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Body Flipbook"));
	
	TentacleOne = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle One"));
	TentacleTwo = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Two"));
	TentacleThree = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Three"));
	TentacleFour = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Four"));
	TentacleFive = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Five"));
	TentacleSix = CreateDefaultSubobject<UTentacleComponent>(TEXT("Tentacle Six"));

	FlipbookComponent->SetupAttachment(RootComponent);
	
	TentacleOne->SetupAttachment(RootComponent);
	TentacleTwo->SetupAttachment(RootComponent);
	TentacleThree->SetupAttachment(RootComponent);
	TentacleFour->SetupAttachment(RootComponent);
	TentacleFive->SetupAttachment(RootComponent);
	TentacleSix->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ALordQBoss::BeginPlay()
{
	Super::BeginPlay();
	
	Tentacles.Add(TentacleOne); //Adds all tentacles to an array for later checks
	Tentacles.Add(TentacleTwo);
	Tentacles.Add(TentacleThree);
	Tentacles.Add(TentacleFour);
	Tentacles.Add(TentacleFive);
	Tentacles.Add(TentacleSix);

	for (UTentacleComponent* Tentacle : Tentacles) //Sets all tentacles to have the same cooldown time as each other
	{
		Tentacle->CooldownTime = CooldownTime;
	}
	
	if(BossWidgetClass) //Adds boss ui to player screen once spawned
	{
		BossUI = Cast<UBossBarWidget>(CreateWidget(GetWorld()->GetFirstPlayerController(), BossWidgetClass));
		if(BossUI)
		{
			BossUI->AddToViewport();
			BossUI->SetupUI(MaxHealth);
			BossUI->UpdateUIColour(FColor::Silver);
			
			CurrentHealth = MaxHealth;
		}
	}
	for(int i = 0; i < TentacleTargets.Num(); i++) //Connects each tentacle to each platform in the arena
	{
		FPlatformTentaclePair& Pair = TentacleTargets[i];
		if(Pair.Platform)
		{
			Pair.Tentacle = Tentacles[i];
		}
	}
	GetWorld()->GetTimerManager().SetTimer(TargetTimer, this, &ALordQBoss::SelectTarget, TargetTime, false); //Starts attack cooldown
	
	
}

// Called every frame
void ALordQBoss::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(Player)
	{
		FlipbookComponent->SetRelativeRotation(Player->FlipbookComponent->GetComponentRotation());
	}
	else
	{
		Player = Cast<ABossPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	}
	if(BossUI) //Ensures UI is in the viewport
	{
		if(!BossUI->IsInViewport())
		{
			BossUI->AddToViewport();
		}
	}
}

// Called to bind functionality to input
void ALordQBoss::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ALordQBoss::SelectTarget()
{
	TArray<AActor*> Platforms; //Gets list of platform actors
	TArray<APlatformActor*> PossibleTargets; //Stored list of possible targets before one is selected
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlatformActor::StaticClass(), Platforms);
	for (AActor* Platform : Platforms)
	{
		APlatformActor* TempPlatform = Cast<APlatformActor>(Platform);
		if(TempPlatform)
		{
			if(TempPlatform->bHasPlayer) //Makes sure player is on that platform before adding it to target list
			{
				PossibleTargets.Add(TempPlatform);
			}
		}
	}
	TArray<APlatformActor*> RemovedTargets;
	for (APlatformActor* Platform : PossibleTargets) //Loops through all possible targets, if there tentacle is trapped its removed from the list of potential attacks
	{
		
		for(FPlatformTentaclePair& TentaclePair : TentacleTargets)
		{
			if(TentaclePair.Platform == Platform)
			{
				if(TentaclePair.Tentacle->bIsTrapped)
				{
					RemovedTargets.Add(Platform);
				}
			}
		}
	}
	for(APlatformActor* Removed : RemovedTargets) //Removes bad targets
	{
		PossibleTargets.Remove(Removed);
	}
	RemovedTargets.Empty();
	if(PossibleTargets.Num() > 0) //Player is on a platform (should always be when level is completed
	{
		
		TargetPlatform = PossibleTargets[0];
		for (FPlatformTentaclePair& TentaclePair : TentacleTargets) //Finds the tentacle linked to that platform
		{
			if(TentaclePair.Platform == TargetPlatform)
			{
				TargetPlatform->BeginAttack();
				GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &ALordQBoss::AttackWarning, AttackTime - 1, false); //Starts the warning animation 1s before attacking 
				GetWorld()->GetTimerManager().SetTimer(AttackTimer, [this, Tentacle = TentaclePair.Tentacle, Platform = TentaclePair.Platform]
				{
					TriggerTentacle(Tentacle,Platform);
				}, AttackTime, false);
				break;
			}
		}
	}
	GetWorld()->GetTimerManager().SetTimer(TargetTimer, this, &ALordQBoss::SelectTarget, TargetTime, false);
}

void ALordQBoss::TriggerTentacle(UTentacleComponent* Tentacle, APlatformActor* Platform)
{
	if(!Tentacle->bIsTrapped) //Only attacks if not trapped
	{
		Tentacle->Attack();
		Platform->DealDamage();
		//UGameplayStatics::PlayWorldCameraShake(GetWorld(), CameraShake, Platform->GetActorLocation(), 0, 99999, 1, false);
		if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
		{
			if (PC->PlayerCameraManager && CameraShake)
			{
				PC->PlayerCameraManager->StartCameraShake(CameraShake, 1.f);
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to attack"))
	}
	
}

bool ALordQBoss::UpdateTentacleStatus(APlatformActor* Platform)
{
	
	for(FPlatformTentaclePair& TentaclePair : TentacleTargets) //Checks if the tentacle that is paired with the platform is on cooldown, if so it becomes trapped
	{
		if(TentaclePair.Platform == Platform)
		{
			if(TentaclePair.Tentacle->bOnCooldown)
			{
				TentaclePair.Tentacle->SetTrapped(); //Cannot be moved
				CheckTentacles(); //Checks if all are trapped
				return true; //Returns if one is found as only 1 is connected to 1 platform
			}
			return false; //If the tentacle for that platform isnt on cooldown it will return false
		}
	}
	return false;
}

void ALordQBoss::CheckTentacles()
{
	for(UTentacleComponent* Tentacle : Tentacles)
	{
		if(!Tentacle->bIsTrapped) //Only makes player damageable if all are trapped so if 1 comes up not trapped returns
		{
			return;
		}
	}
	BossUI->UpdateUIColour(ColourStates[StageIndex]); //Changes colour state from grey to red (indicates damageable)
	bDamageable = true;
}

void ALordQBoss::UpdateLogic()
{
	switch(StageIndex) //Changes what logic the boss uses dependant on the stage they are at
	{
	case 1: ClearTimers(); SearchForPlayer(); break;
	case 2: ClearTimers(); ThrowProjectile(); StartDamageTimer(); TargetTime = 2.5f; break;
	default: break; 
	}
	for (UTentacleComponent* Tentacle : Tentacles)
	{
		Tentacle->SetVisibility(false);
	}
}

void ALordQBoss::ThrowProjectile()
{
	
	FVector Centre = ConveyerBelt->CollisionBox->GetComponentLocation();
	FVector Extent = ConveyerBelt->CollisionBox->GetScaledBoxExtent(); //gets the extent of the conveyer belt so it has an area to spawn the rubble on
	for(int i = 0; i < RubbleSpawnAmount; i++)
	{
		FVector TargetPoint = UKismetMathLibrary::RandomPointInBoundingBox(Centre, Extent); //Gets location to spawn rubble in
		TargetPoint.Z += RubbleHeightOffset; //Spawns it above the enemy by a height of HeightOffset
		FRotator Rotation;
		ARubble* RubbleActor = Cast<ARubble>(GetWorld()->SpawnActor(RubbleClass, &TargetPoint, &Rotation));
	}
	
	GetWorld()->GetTimerManager().SetTimer(TargetTimer, this, &ALordQBoss::ThrowProjectile, TargetTime, false);
}

void ALordQBoss::StartDamageTimer() //Begins the timer/countdown for each instance that the boss becomes vulnerable in the final stage
{
	GetWorld()->GetTimerManager().SetTimer(RubbleDamageTimer, this, &ALordQBoss::SpawnDamageRubble, 10, false);
}

void ALordQBoss::SpawnDamageRubble()
{
	FVector TargetPoint = GetActorLocation();
	TargetPoint.Z += 1000;
	FRotator Rotation;
	ARubble* RubbleActor = Cast<ARubble>(GetWorld()->SpawnActor(RubbleClass, &TargetPoint, &Rotation)); //Spawns rubble above the boss head to hit them
	GetWorld()->GetTimerManager().SetTimer(RubbleDamageTimer, this, &ALordQBoss::SpawnDamageRubble, 10, false);
}

void ALordQBoss::SearchForPlayer() //Searches for player when in phase 2. Specifically targets the current attack points that are between the current and next checkpoint
{
	if(TargetPoints.Num() > 0) //Gets the set target points that correspond to the current checkpoint
	{
		int RandomIndex = FMath::RandRange(0, TargetPoints.Num() - 1);
		AAttackPoint* SelectedPoint = TargetPoints[RandomIndex]; //Randomly selects an index as the next target for its search
		SelectedPoint->StartAttack();
	}
	GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &ALordQBoss::SearchForPlayer, 5, false);
}

void ALordQBoss::ResetVulnerability()
{
	bDamageable = false;
	BossUI->UpdateUIColour(FColor::Silver); //Makes boss invulnerable again
}

void ALordQBoss::ClearTimers() //Clears all timers to prevent previous attacks/actions still running after defeat
{
	GetWorld()->GetTimerManager().ClearTimer(AttackTimer);
	GetWorld()->GetTimerManager().ClearTimer(TargetTimer);
}

void ALordQBoss::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) //Controls damage logic for boss
{
	if(bDamageable)
	{
		if(StageIndex != 2) //Stages 1 & 2 share a flipbook set, stage 3 (index 2) is its own
		{
			if(Stage1DamageFlipbook)
			{
				FlipbookComponent->SetFlipbook(Stage1DamageFlipbook);
			}
		}
		else
		{
			if(Stage3DamageFlipbook)
			{
				FlipbookComponent->SetFlipbook(Stage3DamageFlipbook);
			}
		}
		GetWorld()->GetTimerManager().SetTimer(DamageAnimationTimer, this, &ALordQBoss::ResetDamageAnimation, FlipbookComponent->GetFlipbookLength() - 0.1, false);
		CurrentHealth -= 1;
		if(BossUI)
		{
			BossUI->UpdateUI(CurrentHealth);
		}
		if(CurrentHealth <= 0) //Updates for its 3 stages when hp reaches 0
			{
			if(StageIndex >= 2) //If boss has reached 0 hp in its third phase then die logic begins
			{
				ConveyerBelt->bActive = false;
				BeginDeath();
				return;
			}
			UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld())); //Needs to be called after stage check since stage 3 calls it after the animation plays
			WorldInstance->GetCurrentLogic()->CheckWinCondition(); //Updates level logic for each boss stage
			ResetHealth();

			}
	}
	if(!bDamageable)
	{
		if(Cast<ARubble>(FiredActor)) //Should only make the boss vulnerable again
		{
			bDamageable = true;
			BossUI->UpdateUIColour(ColourStates[StageIndex]);
			GetWorld()->GetFirstPlayerController()->PlayerCameraManager->StartCameraShake(CameraShake, 1.f);
			GetWorld()->GetTimerManager().SetTimer(VulnerabilityTimer, this, &ALordQBoss::ResetVulnerability, 7, false);
		}
	}
	
	
}




void ALordQBoss::ClearStageTwo()
{
	bDamageable = true;
	BossUI->UpdateUIColour(ColourStates[StageIndex]);
}

void ALordQBoss::ResetHealth()
{
	CurrentHealth = MaxHealth;
	StageIndex += 1; //Used to track the stages of the boss, changing ui colour dependent on each stage
	UpdateLogic(); //Updates boss attack logic for each section
	BossUI->UpdateUIColour(FColor::Silver);
	BossUI->PlayHealAnimation(); //Plays the heal animation
	bDamageable = false;
	//GetWorld()->GetTimerManager().SetTimer(HealthCheckTimer, this, &ALordQBoss::UpdateHealth, 2.2, false); //Prevents boss from being damaged during animation
			
}

void ALordQBoss::BeginDeath()
{
	bDying = true;
	FlipbookComponent->SetFlipbook(DeathFlipbook);
	GetWorld()->GetTimerManager().SetTimer(DieTimer, this, &ALordQBoss::Die, FlipbookComponent->GetFlipbookLength() - 0.1, false);
}

void ALordQBoss::Die()
{
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	WorldInstance->GetCurrentLogic()->CheckWinCondition(); //Updates level logic for final boss
	if(BossUI)
	{
		BossUI->RemoveFromViewport();
	}
	Destroy();
}

void ALordQBoss::AttackWarning() //Sets warning animation before attack connects
{
	if(AttackWarningFlipbook)
	{
		FlipbookComponent->SetFlipbook(AttackWarningFlipbook);
	}
	GetWorld()->GetTimerManager().SetTimer(AnimationTimer, this, &ALordQBoss::ResetAnimation, FlipbookComponent->GetFlipbookLength() - 0.1, false);
}

void ALordQBoss::ResetAnimation() //Returns boss flipbook to default state
{
	if(DefaultFlipbook)
	{
		FlipbookComponent->SetFlipbook(DefaultFlipbook);
	}
}

void ALordQBoss::ResetDamageAnimation() //Resets to normal animation state after damage animation plays. Stage 3 has different normal state animations
{
	if(!bDying) //Prevents animation being reset when player has defeated the boss
	{
		if(StageIndex != 2) //Stage 3 is index 2 therefore has its own animations
			{
			FlipbookComponent->SetFlipbook(DefaultFlipbook);
			}
		else
		{
			FlipbookComponent->SetFlipbook(DefaultFlailFlipbook);
		}
	}
	
}
