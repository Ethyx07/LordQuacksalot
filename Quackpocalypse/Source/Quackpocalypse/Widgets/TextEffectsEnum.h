// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class TextEffects : uint8
{
	SHAKE UMETA(DisplayName = "Shake"),
	NORMAL UMETA(DisplayName = "Normal"),
	SMALL UMETA(DisplayName = "Small"),
	BIG UMETA(DisplayName = "Big")
};

class QUACKPOCALYPSE_API TextEffectsEnum
{
public:
	TextEffectsEnum();
};
