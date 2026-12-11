// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyUserWidgetCPP.h"
#include "Components/Button.h"
#include "GameOverWidgetCPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API UGameOverWidgetCPP : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* RetryButton;
	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niveles")
	FName mainMenuName = "MainMenuu";
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* clickSFX;
	
	UFUNCTION()
	void RetryButtonClick();

	UFUNCTION()
	void MainMenuButtonClick();
};
