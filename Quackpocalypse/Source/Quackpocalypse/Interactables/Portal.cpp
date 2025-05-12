// Fill out your copyright notice in the Description page of Project Settings.


#include "Portal.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Kismet/GameplayStatics.h"

class UWorldInstance;
// Sets default values
APortal::APortal()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	PortalComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Portal Body"));
	PortalComponent->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void APortal::BeginPlay()
{
	Super::BeginPlay();
	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
	
}

// Called every frame
void APortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APortal::Interact_Implementation(AActor* Interactor)
{
	IInteractable::Interact_Implementation(Interactor);
	UWorldInstance* WorldInstance = Cast<UWorldInstance>(UGameplayStatics::GetGameInstance(GetWorld()));
	WorldInstance->SetCurrentWorldLogic(LevelKey, bReturningToLobby); 
}

void APortal::BecomeVisible(){
    SetActorEnableCollision(true);
	SetActorHiddenInGame(false);
}