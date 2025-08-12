// Fill out your copyright notice in the Description page of Project Settings.


#include "Portal.h"
#include "Quackpocalypse/LogicManager/WorldInstance.h"
#include "Kismet/GameplayStatics.h"

/**
 * Portal actor that loads player into the respective levels. Stores a key that is sent to the world instance to update logic manager and level stream new level in
 */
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
	SetActorEnableCollision(false); //Portals are initially hidden as currently all portals are in the main area and require NPC interaction before becoming visible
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
	WorldInstance->SetCurrentWorldLogic(LevelKey, bReturningToLobby); //Uses its level key that is set in unreal and whether or not the player returns to the lobby (return requires extra cleanup)
}

void APortal::BecomeVisible(){ //Occurs after talking to specific NPCs or after reaching requirements (beating all previous levels for the boss level)
    SetActorEnableCollision(true);
	SetActorHiddenInGame(false);
}