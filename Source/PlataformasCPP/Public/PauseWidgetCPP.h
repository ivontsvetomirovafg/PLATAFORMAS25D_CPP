// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "PauseWidgetCPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API UPauseWidgetCPP : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// Se ejecuta al crear el widget (equivale al Event Construct)
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* ContinueButton;
	UPROPERTY(meta = (BindWidget))
	UButton* RestartButton;
	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton;
	UPROPERTY(meta = (BindWidget))
	UButton* ExitButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niveles")
	FName mainMenuName = "MainMenuu";
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* clickSFX;
	
	UFUNCTION()
	void OnContinueButton();

	UFUNCTION()
	void OnRestartButton();

	UFUNCTION()
	void OnMainMenuButton();

	UFUNCTION()
	void OnExitButton();
};
