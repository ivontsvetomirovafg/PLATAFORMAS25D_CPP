// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TriggerCambioCamCPP.generated.h"

class UBoxComponent;

UCLASS()
class PLATAFORMASCPP_API ATriggerCambioCamCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATriggerCambioCamCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere, Category = Variables)
	float anguloAntes = 0.0f;

	UPROPERTY(EditAnywhere, Category = Variables)
	float nuevoAngulo = 90.0f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UBoxComponent* collider;
	
	UFUNCTION()
	void OnCamTriggerBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
};
