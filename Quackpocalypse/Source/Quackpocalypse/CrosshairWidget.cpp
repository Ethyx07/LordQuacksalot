// Fill out your copyright notice in the Description page of Project Settings.


#include "CrosshairWidget.h"

#include "WesternPlayer.h"
#include "Kismet/GameplayStatics.h"

void UCrosshairWidget::PlayReloadAnimation()
{
	PlayAnimation(ReloadAnimation);
}

void UCrosshairWidget::ReloadComplete()
{
	if(Owner)
	{
		Cast<AWesternPlayer>(Owner)->bCanFire = true;
	}
}

void UCrosshairWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0); //Gets Playercontroller and sets mouse pos to its current pos
	if(PC)
	{
		float PosX;
		float PosY;

		PC->GetMousePosition(PosX, PosY);
		SetPositionInViewport(FVector2D(PosX, PosY));

		
	}
}
