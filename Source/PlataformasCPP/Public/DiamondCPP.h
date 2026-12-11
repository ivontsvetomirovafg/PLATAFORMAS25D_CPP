// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DiamondCPP.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PLATAFORMASCPP_API ADiamondCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADiamondCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USphereComponent* collider; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UStaticMeshComponent* mesh; 

	UPROPERTY(EditAnywhere, Category = Variables)
	float rotationSpeed = 90.0f; 
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* diamondSFX;

	UFUNCTION()
	void OnDiamondBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	   UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
};
