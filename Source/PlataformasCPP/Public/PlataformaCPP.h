// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlataformaCPP.generated.h"
class UBoxComponent;
UCLASS()
class PLATAFORMASCPP_API APlataformaCPP : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlataformaCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere)
	FVector PosA = FVector::ZeroVector;

	UPROPERTY(EditAnywhere)
	FVector PosB = FVector(0.0f, 500.0f, 0.0f);

	FVector PosInicial;

	float tiempo = 0.0f;   
	float platf = 0.0f;   

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* meshPlataforma;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UBoxComponent* box;
};
