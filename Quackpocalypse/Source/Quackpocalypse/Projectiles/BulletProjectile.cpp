// Fill out your copyright notice in the Description page of Project Settings.


#include "BulletProjectile.h"

#include "Quackpocalypse/Enemy/CowboyDuckController.h"
#include "Quackpocalypse/Interfaces/Damageable.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Player/WesternPlayer.h"

// Sets default values
ABulletProjectile::ABulletProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Bullet Projectile"));
	CollisionBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Box"));

	RootComponent = FlipbookComponent;
	
	//FlipbookComponent->SetupAttachment(RootComponent);
	CollisionBox->SetupAttachment(FlipbookComponent);

	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ABulletProjectile::OnBulletOverlap);
}

// Called when the game starts or when spawned
void ABulletProjectile::BeginPlay()
{
	Super::BeginPlay();
	CollisionBox->SetUseCCD(true);
	GetWorld()->GetTimerManager().SetTimer(Lifespan, this, &ABulletProjectile::EndLifespan, 5, false);
	
}

// Called every frame
void ABulletProjectile::Tick(float DeltaTime)
{
	if(!IsValid(OwningActor))
	{
		Destroy();
		return;
	}
	Super::Tick(DeltaTime);
	FVector NextLocation = GetActorLocation() + MovementDirection * MovementSpeed * DeltaTime;
	AddActorWorldOffset(MovementDirection * MovementSpeed * DeltaTime, true);
	if(MovementDirection.Y < 0)
	{
		if(OwningActor)
		{
			if(Cast<APaperPlayer>(OwningActor))
			{
				FlipbookComponent->SetRelativeRotation(Cast<APaperPlayer>(OwningActor)->FlipbookComponent->GetRelativeRotation());
			}
			else if(Cast<ACowboyDuckController>(OwningActor))
			{
			FlipbookComponent->SetRelativeRotation(Cast<ACowboyDuckController>(OwningActor)->Controlled->EnemyFlipbook->GetRelativeRotation());
			}
		}
		//FlipbookComponent->SetRelativeRotation(FlipbookComponent->GetRelativeRotation() + FRotator(0,180,0));
		//bIsFlipped = true;
	}
	if(OwningActor && bRotates) //Allows for projectiles (egg) that are suppose to spin to spin
	{
		FlipbookComponent->AddLocalRotation(FRotator(10,0,0));
	}
	
}

void ABulletProjectile::OnBulletOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if(OtherActor != OwningActor && OwningActor)
	{
		if(OtherActor->Implements<UDamageable>()) //Checks if actor it collides with implements the Damageable interface and if so executes its function
		{
			IDamageable::Execute_DealDamage(OtherActor, OtherActor, OwningActor);
			
		}
		Destroy();
	}
	
}

void ABulletProjectile::EndLifespan()
{
	Destroy();
}

