// Fill out your copyright notice in the Description page of Project Settings.


#include "MyMainMenuCPP.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"


void AMyMainMenuCPP::BeginPlay()
{
	Super::BeginPlay();	

	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!IsValid(playerController))
	{
		return;
	}

	if (IsValid (mainMenuWidget))
	{
		UUserWidget* mainMenu = CreateWidget<UUserWidget>(playerController, mainMenuWidget);
		if (IsValid(mainMenu))
		{
			mainMenu->AddToViewport();
		}
	}
	if (IsValid(menuMusic))
	{
		UGameplayStatics::PlaySound2D(this, menuMusic);
	}
	
	playerController->bShowMouseCursor = true;
}
