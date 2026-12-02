// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TrampaPinchosCPP.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class PLATAFORMASCPP_API ATrampaPinchosCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATrampaPinchosCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UBoxComponent* box;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UStaticMeshComponent* staticMesh;

	UPROPERTY(EditAnywhere, Category = Variables)
	float damage = 100.0f;

	UFUNCTION()
	void OnTrampaBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
	   UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
};
