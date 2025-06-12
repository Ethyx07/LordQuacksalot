// Fill out your copyright notice in the Description page of Project Settings.


#include "CrosshairWidget.h"

#include "Quackpocalypse/Player/WesternPlayer.h"
#include "Kismet/GameplayStatics.h"

void UCrosshairWidget::PlayReloadAnimation()
{
	PlayAnimation(ReloadAnimation);
}

void UCrosshairWidget::ReloadComplete()
{
	if(Owner)
	{
		AWesternPlayer* Player = Cast<AWesternPlayer>(Owner);
		Player->bCanFire = true;
		Player->GunFlipbook->SetFlipbook(Player->DefaultGunFlipbook);
	}
}

void UCrosshairWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0); //Gets Playercontroller and sets mouse pos to its current pos
	if(PC)
	{
		AWesternPlayer* Player = Cast<AWesternPlayer>(Owner);
		if(Player)
		{
			if(!Player->PauseMenuWidget->bInPauseMenu)
			{
				SetRenderOpacity(1);
				float PosX;
				float PosY;

				PC->GetMousePosition(PosX, PosY);
				SetPositionInViewport(FVector2D(PosX, PosY));
			}
			else
			{
				SetRenderOpacity(0);
			}
		}
		

		
	}
}
