// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "WinWidgetCPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API UWinWidgetCPP : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	// Los nombres deben coincidir EXACTAMENTE con los del widget en el editor
	UPROPERTY(meta = (BindWidget))
	UButton* NEXTLEVEL;
	UPROPERTY(meta = (BindWidget))
	UButton* MAINMENU;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* WinCoinsText;
	UPROPERTY(meta = (BindWidget))
	UTextBlock* WinDiamondText;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* clickSFX;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niveles")
	FName nextLevelName = "Lvl2";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niveles")
	FName mainMenuName = "MainMenuu";

	UFUNCTION()
	void UpdateDiamond();

	UFUNCTION()
	void UpdateColeccionables();

	UFUNCTION()
	void OnNextLevelClicked();

	UFUNCTION()
	void OnMainMenuClicked();
};
