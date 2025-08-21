// Fill out your copyright notice in the Description page of Project Settings.


#include "CrosshairWidget.h"

#include "Quackpocalypse/Player/WesternPlayer.h"
#include "Kismet/GameplayStatics.h"

/*
 * The custom crosshair widget used for the player in the wild west and final level. Uses a custom image and animation for each time the player shoots
 */
void UCrosshairWidget::PlayReloadAnimation()
{
	PlayAnimation(ReloadAnimation); //Calls the PlayAnimation blueprint function that runs the animation made in Unreal
}

void UCrosshairWidget::ReloadComplete() //Waits for animation to complete and then allows player to shoot again. Is called from the blueprint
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
				SetPositionInViewport(FVector2D(PosX, PosY)); //Ensures that the widget remains at the current mouse location in the screens 2D space
			}
			else
			{
				SetRenderOpacity(0); //Hides the crosshair when player is in the pause menu, uses the normal mouse instead
			}
		}
		

		
	}
}
