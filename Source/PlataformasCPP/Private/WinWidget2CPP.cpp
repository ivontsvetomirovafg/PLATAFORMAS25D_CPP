// Fill out your copyright notice in the Description page of Project Settings.


#include "WinWidget2CPP.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MyGameInstance.h"

void UWinWidget2CPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (IsValid(MainMenuButton))
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UWinWidget2CPP::OnMainMenuButtonClicked);
	}
	if (IsValid(ExitButton))
	{
		ExitButton->OnClicked.AddDynamic(this, &UWinWidget2CPP::OnExitButtonClicked);
	}

	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(myGameInstance))
	{
		if (IsValid(CoinsText))
		{
			CoinsText->SetText(FText::FromString(TEXT("x") + FString::FromInt(myGameInstance->coleccionable)));
		}
		if (IsValid(DiamondText))
		{
			DiamondText->SetText(FText::FromString(TEXT("x") + FString::FromInt(myGameInstance->diamantes)));
		}
	}
}

void UWinWidget2CPP::OnMainMenuButtonClicked()
{
	UGameplayStatics::OpenLevel(this, mainMenuName);
}

void UWinWidget2CPP::OnExitButtonClicked()
{
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	UKismetSystemLibrary::QuitGame(this, playerController, EQuitPreference::Quit, false);
}
