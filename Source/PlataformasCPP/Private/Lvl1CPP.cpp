// Fill out your copyright notice in the Description page of Project Settings.

#include "Lvl1CPP.h"
#include "EngineUtils.h"
#include "MyCharacterCPP.h" 
#include "WinWidgetCPP.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

void ALvl1CPP::BeginPlay()
{
	Super::BeginPlay();

	for (TActorIterator<AActor> actor(GetWorld()); actor; ++actor)
	{
		if (actor->ActorHasTag("Meta"))
		{
			winTrigger = actor->FindComponentByClass<UBoxComponent>();
		}
	}

	if (IsValid(winTrigger))
	{
		winTrigger->OnComponentBeginOverlap.AddDynamic(this, &ALvl1CPP::Win);
	}
}

void ALvl1CPP::Win(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComponent,
		int bodyIndex, bool isSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(otherActor);
	if (!IsValid(prota))
	{
		return;
	}
	
	if (IsValid(winSFX))
	{
		UGameplayStatics::PlaySound2D(this, winSFX);
	}

	if (IsValid(prota->musicComponent))
	{
		prota->musicComponent->Stop();
	}
	
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (IsValid(winWidgetClass) && (playerController))
	{
		UUserWidget* widget = CreateWidget<UUserWidget>(playerController, winWidgetClass);
		if (IsValid (widget))
		{
			widget->AddToViewport();
		}
	}
	prota->DisableInput(playerController);
	prota->horizontal = 0.0f;
	
	if (IsValid(playerController)) // Set Show Mouse Cursor
	{
		playerController->bShowMouseCursor = true;
	}
}