// Fill out your copyright notice in the Description page of Project Settings.


#include "WinWidgetCPP.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "MyGameInstance.h"

// Equivale al Event Construct: se ejecuta al crearse el widget
void UWinWidgetCPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	// BOTONES //

 	if (IsValid(NEXTLEVEL))
	{
		NEXTLEVEL->OnClicked.AddDynamic(this, &UWinWidgetCPP::OnNextLevelClicked);
	}
	if (IsValid(MAINMENU))
	{
		MAINMENU->OnClicked.AddDynamic(this, &UWinWidgetCPP::OnMainMenuClicked);
	}
	
	UpdateDiamond();
	UpdateColeccionables();
}

void UWinWidgetCPP::UpdateDiamond()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());

	if (IsValid(gameInstance) && IsValid(WinDiamondText))
	{
		WinDiamondText->SetText(FText::FromString(TEXT("x") + FString::FromInt(gameInstance->diamantes)));
	}
}

void UWinWidgetCPP::UpdateColeccionables()
{
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());

	if (IsValid(gameInstance) && IsValid(WinCoinsText))
	{
		WinCoinsText->SetText(FText::FromString(TEXT("x") + FString::FromInt(gameInstance->coleccionable))); 
	}
}

void UWinWidgetCPP::OnNextLevelClicked()
{
	if (IsValid(clickSFX))
	{
		UGameplayStatics::PlaySound2D(this, clickSFX);
	}
	UMyGameInstance* gameInstance = Cast<UMyGameInstance>(GetGameInstance());

	if (IsValid(gameInstance))
	{
		gameInstance->life = 100.f; 
		gameInstance->diamantes = 0;
		gameInstance->coleccionable = 0;
	}

	UGameplayStatics::OpenLevel(this, nextLevelName);
}

void UWinWidgetCPP::OnMainMenuClicked()
{
	if (IsValid(clickSFX))
	{
		UGameplayStatics::PlaySound2D(this, clickSFX);
	}
	UGameplayStatics::OpenLevel(this, mainMenuName);
}
