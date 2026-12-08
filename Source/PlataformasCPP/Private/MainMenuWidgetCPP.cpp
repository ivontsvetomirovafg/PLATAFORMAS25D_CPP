// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenuWidgetCPP.h"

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
	UGameplayStatics::OpenLevel(this, "Lvl1");
}

void UMainMenuWidgetCPP::ExitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
