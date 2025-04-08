// Copyright Epic Games, Inc. All Rights Reserved.

#include "QuackpocalypseGameMode.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "UObject/ConstructorHelpers.h"

AQuackpocalypseGameMode::AQuackpocalypseGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/Blueprints/Character/BP_PaperPlayer"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
