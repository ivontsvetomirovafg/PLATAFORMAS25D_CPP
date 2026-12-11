// Fill out your copyright notice in the Description page of Project Settings.


#include "GameOverWidgetCPP.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "MyGameInstance.h"

void UGameOverWidgetCPP::NativeConstruct()
{
	Super::NativeConstruct();
	if (IsValid(RetryButton))
	{
		RetryButton->OnClicked.AddDynamic(this, &UGameOverWidgetCPP::RetryButtonClick);
	}
	if (IsValid(MainMenuButton))
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UGameOverWidgetCPP::MainMenuButtonClick);
	}
}

void UGameOverWidgetCPP::RetryButtonClick()
{
	if (IsValid(clickSFX))
	{
		UGameplayStatics::PlaySound2D(this, clickSFX);
	}
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(myGameInstance))
	{
		myGameInstance->lives = 3;
		myGameInstance->life = 100.0f;
		myGameInstance->diamantes = 0;
		myGameInstance->coleccionable = 0;
	}

	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (IsValid(playerController))
	{
		playerController->SetInputMode(FInputModeGameOnly()); // El input vuelve al juego (no a la UI)
		playerController->bShowMouseCursor = false;
	}

	// Get Current Level Name + Open Level
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void UGameOverWidgetCPP::MainMenuButtonClick()
{
	if (IsValid(clickSFX))
	{
		UGameplayStatics::PlaySound2D(this, clickSFX);
	}
	UGameplayStatics::OpenLevel(this, mainMenuName);
}
