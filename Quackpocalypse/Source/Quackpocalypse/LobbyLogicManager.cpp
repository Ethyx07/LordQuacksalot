// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyLogicManager.h"
#include "GameFramework/PlayerStart.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"

void ALobbyLogicManager::OnLevelStart()
{
	Super::OnLevelStart();
	
}

void ALobbyLogicManager::CheckWinCondition()
{
	Super::CheckWinCondition();
}

void ALobbyLogicManager::OnLevelEnd()
{
	Super::OnLevelEnd();
}

void ALobbyLogicManager::OnLevelReturn()
{
	APaperPlayer* TempPlayer =  Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	Player = GetWorld()->SpawnActor<APaperPlayer>(PlayerClass);
	Player->SetActorLocation(PlayerStart->GetActorLocation());
	TempPlayer->GetController()->Possess(Player);
	TempPlayer->Destroy();
	PlayerController->SetViewTargetWithBlend(Player->FollowCamera, 0.5);
	if(Player->DialogueWidget)
	{
		Player->DialogueWidget->DialogueText->SetText(FText::FromString("BEEENNNSAASS"));
	}
	
}
