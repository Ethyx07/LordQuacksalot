// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC.h"

#include "Quackpocalypse/Player/PaperPlayer.h"

// Sets default values
ANPC::ANPC()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	CharacterFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Character Flipbook"));
	DialogueFlipbook = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Dialogue Flipbook"));
	CollisionBox = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision Box"));
	RootComponent = CharacterFlipbook;
	DialogueFlipbook->SetupAttachment(RootComponent);
	CollisionBox->SetupAttachment(RootComponent);
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ANPC::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ANPC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ANPC::Interact_Implementation(AActor* Interactor)
{
	if(NPCDialogueTable)
	{
		TArray<FDialogueRow*> Rows;
		NPCDialogueTable->GetAllRows(TEXT("Gathering Rows"), Rows);
		for(FDialogueRow* Row : Rows)
		{
			if(Row->Name == NPCName && Row->Index == DialogueIndex)
			{
				DialogueList = Row->Dialogue;
				APaperPlayer* Player = Cast<APaperPlayer>(Interactor);
				Player->DialogueWidget->UpdateText(DialogueList[InstanceIndex]);
				InstanceIndex += 1;
				if(InstanceIndex > DialogueList.Num() - 1)
				{
					InstanceIndex = 0;
				}
				return;
			}
		}
	}
}

void ANPC::ShowSpeechBubble()
{
	DialogueFlipbook->SetVisibility(true);
	GetWorld()->GetTimerManager().SetTimer(NPCDialogueTimer, this, &ANPC::HideSpeechBubble, 0.5, false);
}

void ANPC::HideSpeechBubble()
{
	DialogueFlipbook->SetVisibility(false);
}

