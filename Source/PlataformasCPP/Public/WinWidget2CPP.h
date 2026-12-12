// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "WinWidget2CPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API UWinWidget2CPP : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// Se ejecuta al crear el widget (equivale al Event Construct)
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ExitButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CoinsText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DiamondText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niveles")
	FName mainMenuName = "MainMenuu";

	UFUNCTION()
	void OnMainMenuButtonClicked();

	UFUNCTION()
	void OnExitButtonClicked();
};
