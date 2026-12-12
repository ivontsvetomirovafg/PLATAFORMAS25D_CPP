// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidgetCPP.h"

#include "MyGameInstance.h"
#include "Kismet/GameplayStatics.h"

void UMainMenuWidgetCPP::NativeConstruct()
{
	Super::NativeConstruct();
	if (IsValid(PlayButton))
	{
		PlayButton->OnClicked.AddDynamic(this, &UMainMenuWidgetCPP::PlayButtonClicked);
	}
	
	if (IsValid(ExitButton))
	{
		ExitButton->OnClicked.AddDynamic(this, &UMainMenuWidgetCPP::ExitButtonClicked);
	}
}

void UMainMenuWidgetCPP::PlayButtonClicked()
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

	UGameplayStatics::OpenLevel(this, "Lvl1");
}

void UMainMenuWidgetCPP::ExitButtonClicked()
{
	if (IsValid(clickSFX))
	{
		UGameplayStatics::PlaySound2D(this, clickSFX);
	}
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
