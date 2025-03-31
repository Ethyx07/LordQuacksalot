// Fill out your copyright notice in the Description page of Project Settings.


#include "CowboyDuckController.h"

ACowboyDuckController::ACowboyDuckController()
{
}

void ACowboyDuckController::BeginPlay()
{
	Super::BeginPlay();
	TargetPlayer = GetWorld()->GetFirstPlayerController()->GetPawn();
}
