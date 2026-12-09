// Fill out your copyright notice in the Description page of Project Settings.


#include "PauseWidgetCPP.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "MyCharacterCPP.h"

void UPauseWidgetCPP::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (IsValid(ContinueButton))
	{
		ContinueButton->OnClicked.AddDynamic(this, &UPauseWidgetCPP::OnContinueButton);
	}
	if (IsValid(RestartButton))
	{
		RestartButton->OnClicked.AddDynamic(this, &UPauseWidgetCPP::OnRestartButton);
	}
	if (IsValid(MainMenuButton))
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UPauseWidgetCPP::OnMainMenuButton);
	}
	if (IsValid(ExitButton))
	{
		ExitButton->OnClicked.AddDynamic(this, &UPauseWidgetCPP::OnExitButton);
	}
}

void UPauseWidgetCPP::OnContinueButton()
{
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (IsValid(prota))
	{
		prota->Pause(FInputActionValue());
	}
}

void UPauseWidgetCPP::OnRestartButton()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void UPauseWidgetCPP::OnMainMenuButton()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	UGameplayStatics::OpenLevel(this, mainMenuName);
}

void UPauseWidgetCPP::OnExitButton()
{
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	UKismetSystemLibrary::QuitGame(this, playerController, EQuitPreference::Quit, false);
}
