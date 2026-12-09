// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "TroncosHorizontalCPP.generated.h"

class UStaticMeshComponent;
class AMyCharacterCPP;

UCLASS()
class PLATAFORMASCPP_API ATroncosHorizontalCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATroncosHorizontalCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* meshTronco;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UCapsuleComponent* colision;

	UFUNCTION()
	void TroncoHit(UPrimitiveComponent* hitComponent, AActor* otherActor,
		UPrimitiveComponent* otherComponent, FVector normalImpulse, const FHitResult& hit);
};
