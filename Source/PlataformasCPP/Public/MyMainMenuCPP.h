// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainMenuWidgetCPP.h"
#include "Engine/LevelScriptActor.h"
#include "MyMainMenuCPP.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API AMyMainMenuCPP : public ALevelScriptActor
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UMainMenuWidgetCPP> mainMenuWidget;

	virtual void BeginPlay() override;
};
