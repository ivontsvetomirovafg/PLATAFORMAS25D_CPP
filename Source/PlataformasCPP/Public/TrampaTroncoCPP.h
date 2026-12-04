// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyCharacterCPP.h"
#include "GameFramework/Actor.h"
#include "TrampaTroncoCPP.generated.h"

class UStaticMeshComponent;
class UCapsuleComponent;
class MyCharacterCPP;

UCLASS()
class PLATAFORMASCPP_API ATrampaTroncoCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATrampaTroncoCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:		
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	float alpha;
	FVector PosA;
	FVector PosB;
	FVector PosInicial;
	float tronco;
	float rotacionTronco;
	FTimerHandle timerDesplazar;
	
	UPROPERTY()
	AMyCharacterCPP* prota;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* meshTronco;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UCapsuleComponent* colision;
	
	UFUNCTION()
	void TroncoBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	void DesplazarPlayer();
	void DespuesDelay(); 
};
