// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnAttack.generated.h"

class UNiagaraComponent;
class USphereComponent;

UCLASS()
class PLATAFORMASCPP_API ASpawnAttack : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpawnAttack();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	float speed = 500;
	float damage = 10;
	bool lvl2 = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USphereComponent* collider;   

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UNiagaraComponent* mesh; 
	
	UFUNCTION()
	void OnDamageBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
};
