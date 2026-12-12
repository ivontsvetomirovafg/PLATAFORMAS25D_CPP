// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyCharacterCPP.h"
#include "GameFramework/Actor.h"
#include "TrampaTroncoHorizontalCPP.generated.h"

UCLASS()
class PLATAFORMASCPP_API ATrampaTroncoHorizontalCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATrampaTroncoHorizontalCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	float alpha = 0.0f;
	
	UPROPERTY(EditAnywhere)
	FVector PosA = FVector::ZeroVector;
	UPROPERTY(EditAnywhere)
	FVector PosB = FVector(0.0f, 1000.0f, 0.0f);
	FVector PosInicial;
	
	UPROPERTY(EditAnywhere, Category = Variables)
	bool lvl2 = false;
	
	bool golpeando = false;
	float tronco = 0.0f;
	UPROPERTY(EditAnywhere)
	float velocidad = 0.33f;
	float rotacionTronco = 0.0f;
	UPROPERTY(EditAnywhere)
	float velocidadGiro = 90.0F;
	
	FTimerHandle timerDesplazar;
	
	UPROPERTY()
	AMyCharacterCPP* prota;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* meshTronco;
	UPROPERTY(VisibleAnywhere)
	USceneComponent* raiz;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UCapsuleComponent* colision;
	
	UFUNCTION()
	void TroncoBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	void DesplazarPlayer();
	void DespuesDelay(); 
};
