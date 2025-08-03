// Fill out your copyright notice in the Description page of Project Settings.


#include "NPC.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Quackpocalypse/Player/PaperPlayer.h"
#include "Quackpocalypse/Player/WesternPlayer.h"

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
	APaperPlayer* Player = Cast<APaperPlayer>(GetWorld()->GetFirstPlayerController()->GetPawn());
	if(Player)
	{
		CharacterFlipbook->SetRelativeRotation(Player->GetActorRotation() + FRotator(0,90,0));
	}

}

void ANPC::Interact_Implementation(AActor* Interactor)
{
	if(!bWaiting)
	{
		PlayerActor = Interactor;
		SelectDialogue();
		NextLineIndex();
		bTalking = true;
		if(NPCDialogueTable)
		{
			TArray<FDialogueRow*> Rows;
			NPCDialogueTable->GetAllRows(TEXT("Gathering Rows"), Rows);
			for(FDialogueRow* Row : Rows)
			{
				if(Row->Name == NPCName && Row->Index == DialogueIndex)
				{
					DialogueList = Row->Dialogue;
					DialogueEffects = Row->TextEffectSet;
					APaperPlayer* Player = Cast<APaperPlayer>(Interactor);
					Player->DialogueWidget->CurrentNPC = this;
					Player->PaperPlayerWidget->HideInteract();
					Player->DialogueWidget->UpdateText(DialogueList[InstanceIndex]);
					Player->DialogueStarted();
					Player->GetCharacterMovement()->DisableMovement();
					return;
				}
			}
		}
	}
	
}

void ANPC::NextLineIndex()
{
	if(FlipbookList.Contains("Talk"))
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Talk"]);
	}
}

void ANPC::ShowSpeechBubble()
{
	if(!bTalking) //Only stops showing when bTalking is false
	{
		DialogueFlipbook->SetVisibility(true);
		GetWorld()->GetTimerManager().SetTimer(NPCDialogueTimer, this, &ANPC::HideSpeechBubble, 0.2, false);
	}

}

void ANPC::HideSpeechBubble() //This being set at the same time means it stays showing but will only change if they are talking or not facing it anymore
{
	DialogueFlipbook->SetVisibility(false);
}
	

void ANPC::EndDialogue()
{
	if(FlipbookList.Contains("Idle"))
	{
		CharacterFlipbook->SetFlipbook(FlipbookList["Idle"]);
	}
	DialogueIndex += 1;
	InstanceIndex = 0;
	bTalking = false;
	APaperPlayer* Player = Cast<APaperPlayer>(PlayerActor);
	if(Player)
	{
		Player->DialogueFinished();
		Player->GetCharacterMovement()->MovementMode = MOVE_Walking;
		
	}
}

void ANPC::SelectDialogue() //Finds all rows with the npc name. Gets total number of these rows. Randomly sets index to between 1 and this number of rows - 1 (0 will always be the introductory dialogue)
{
	int DialogueQuantity = 0;
	if(DialogueIndex != 0)
	{
		TArray<FDialogueRow*> Rows;
		NPCDialogueTable->GetAllRows("Dialogue Selection", Rows);
		for(FDialogueRow* Row : Rows)
		{
			if(Row->Name == NPCName)
			{
				DialogueQuantity += 1;
			}
		}
		if(DialogueQuantity > 2)
		{
			DialogueIndex = FMath::RandRange(1, DialogueQuantity - 1);
		}
		else
		{
			DialogueIndex = 1; //All NPCs must have 2 dialogues. An introductory one and a secondary one afterwards
		}
		
	}
}

