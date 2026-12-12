// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Engine/LevelScriptActor.h"
#include "Lvl2CPP.generated.h"

class UWinWidget2CPP;
/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API ALvl2CPP : public ALevelScriptActor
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
	TSubclassOf<UWinWidget2CPP> winWidgetClass;

};
