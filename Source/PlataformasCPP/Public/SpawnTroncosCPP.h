// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnTroncosCPP.generated.h"

class UArrowComponent;
class ATroncosHorizontalCPP; 

UCLASS()
class PLATAFORMASCPP_API ASpawnTroncosCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASpawnTroncosCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UArrowComponent* spawn;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATroncosHorizontalCPP> troncoRodante;

	UPROPERTY(EditAnywhere)
	float tiempoSpawn = 2.5f;
	FTimerHandle timerSpawn;

	void SpawnTronco(); 
};
