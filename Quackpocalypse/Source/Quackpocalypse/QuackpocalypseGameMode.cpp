// Copyright Epic Games, Inc. All Rights Reserved.

#include "QuackpocalypseGameMode.h"
#include "QuackpocalypseCharacter.h"
#include "UObject/ConstructorHelpers.h"

AQuackpocalypseGameMode::AQuackpocalypseGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
