// Fill out your copyright notice in the Description page of Project Settings.


#include "LordQBoss.h"

#include "Kismet/GameplayStatics.h"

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
	
	TentacleOne->SetupAttachment(FlipbookComponent);
	TentacleTwo->SetupAttachment(FlipbookComponent);
	TentacleThree->SetupAttachment(FlipbookComponent);
	TentacleFour->SetupAttachment(FlipbookComponent);
	TentacleFive->SetupAttachment(FlipbookComponent);
	TentacleSix->SetupAttachment(FlipbookComponent);
}

// Called when the game starts or when spawned
void ALordQBoss::BeginPlay()
{
	Super::BeginPlay();
	TArray<UTentacleComponent*> Tentacles; //Creates the array that will be used to pair platforms to tentacles
	Tentacles.Add(TentacleOne);
	Tentacles.Add(TentacleTwo);
	Tentacles.Add(TentacleThree);
	Tentacles.Add(TentacleFour);
	Tentacles.Add(TentacleFive);
	Tentacles.Add(TentacleSix);

	if(BossWidgetClass) //Adds boss ui to player screen once spawned
	{
		BossUI = Cast<UBossBarWidget>(CreateWidget(GetWorld()->GetFirstPlayerController(), BossWidgetClass));
		if(BossUI)
		{
			BossUI->AddToViewport();
			BossUI->SetupUI(MaxHealth);
			BossUI->UpdateUIColour(ColourStates[ColourIndex]);
			
			CurrentHealth = MaxHealth;
		}
	}
	for(int i = 0; i < TentacleTargets.Num(); i++) //Connects each tentacle to each platform in the arena
	{
		FPlatformTentaclePair& Pair = TentacleTargets[i];
		if(Pair.Platform)
		{
			Pair.Tentacle = Tentacles[i];
			UE_LOG(LogTemp, Warning, TEXT("%s, %s"), *Pair.Platform->GetName(), *Pair.Tentacle->GetName())
		}
	}
	GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &ALordQBoss::SelectTarget, 10, false); //Starts attack cooldown
	//UGameplayStatics::PlayWorldCameraShake()
	
}

// Called every frame
void ALordQBoss::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if(Player)
	{
		RootComponent->SetRelativeRotation(Player->GetActorRotation()); //Ensures boss faces player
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
	if(PossibleTargets.Num() > 0) //Player is on a platform (should always be when level is completed
	{
		TargetPlatform = PossibleTargets[0];
		for (FPlatformTentaclePair& TentaclePair : TentacleTargets) //Finds the tentacle linked to that platform
		{
			if(TentaclePair.Platform == TargetPlatform)
			{
				TentaclePair.Tentacle->Attack();
				break;
			}
		}
	}
	GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &ALordQBoss::SelectTarget, 10, false);
}



void ALordQBoss::DealDamage_Implementation(AActor* HitActor, AActor* FiredActor) //Controls damage logic for boss
{
	if(bDamageable)
	{
		CurrentHealth -= 1;
		if(BossUI)
		{
			BossUI->UpdateUI(CurrentHealth);
		}
		if(CurrentHealth <= 0) //Updates for its 3 stages when hp reaches 0
			{
			if(ColourIndex >= 2) //If boss has reached 0 hp in its third phase then die logic begins
			{
				Die();
				return;
			}
			CurrentHealth = MaxHealth;
			ColourIndex += 1; //Used to track the stages of the boss, changing ui colour dependent on each stage
			BossUI->UpdateUIColour(ColourStates[ColourIndex]);
			BossUI->PlayHealAnimation(); //Plays the heal animation
			bDamageable = false;
			GetWorld()->GetTimerManager().SetTimer(HealthCheckTimer, this, &ALordQBoss::UpdateHealth, 2.2, false); //Prevents boss from being damaged during animation
			}
	}
	
	
}


void ALordQBoss::UpdateHealth()
{
	bDamageable = true; //Allows boss to take damage again
}

void ALordQBoss::Die()
{
	if(BossUI)
	{
		BossUI->RemoveFromViewport();
	}
	Destroy();
}
