// Fill out your copyright notice in the Description page of Project Settings.


#include "Lvl2CPP.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "MyCharacterCPP.h"
#include "WinWidget2CPP.h"
#include "Components/AudioComponent.h"

void ALvl2CPP::BeginPlay()
{
	Super::BeginPlay();

	AMyCharacterCPP* prota= Cast<AMyCharacterCPP>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (IsValid(prota))
	{
		prota->anguloCamino = 90.0f;
	}

	for (TActorIterator<AActor> actor(GetWorld()); actor; ++actor)
	{
		if (actor->ActorHasTag("Meta"))
		{
			winTrigger = actor->FindComponentByClass<UBoxComponent>();
		}
	}

	if (IsValid(winTrigger))
	{
		winTrigger->OnComponentBeginOverlap.AddDynamic(this, &ALvl2CPP::Win);
	}
}

void ALvl2CPP::Win(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComponent,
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
	if (IsValid(winWidgetClass) && IsValid(playerController))
	{
		UWinWidget2CPP* widget = CreateWidget<UWinWidget2CPP>(playerController, winWidgetClass);
		if (IsValid(widget))
		{
			widget->AddToViewport();
		}
	}
	prota->DisableInput(playerController);
	prota->horizontal = 0.0f;

	if (IsValid(playerController)) 
	{
		playerController->bShowMouseCursor = true;
	}
}