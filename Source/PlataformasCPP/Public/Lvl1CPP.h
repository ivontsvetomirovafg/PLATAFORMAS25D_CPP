// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WinWidgetCPP.h"
#include "Components/BoxComponent.h"
#include "Engine/LevelScriptActor.h"
#include "Lvl1CPP.generated.h"

class UWinWidgetCPP;
class AMyCharacterCPP;

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API ALvl1CPP : public ALevelScriptActor
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	UBoxComponent* winTrigger;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* winSFX;
	
	virtual void BeginPlay() override;

	UFUNCTION()
	void Win(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComponent,
		int bodyIndex, bool isSweep, const FHitResult& sweepResult);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UWinWidgetCPP> winWidgetClass;
};
