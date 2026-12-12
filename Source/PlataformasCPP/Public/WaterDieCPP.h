// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "WaterDieCPP.generated.h"

UCLASS()
class PLATAFORMASCPP_API AWaterDieCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWaterDieCPP();
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = Components)
	UBoxComponent* trigger;

	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
};
