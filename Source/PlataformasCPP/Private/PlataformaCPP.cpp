// Fill out your copyright notice in the Description page of Project Settings.


#include "PlataformaCPP.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
APlataformaCPP::APlataformaCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	meshPlataforma = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("meshPlataforma"));
	SetRootComponent(meshPlataforma);

	box = CreateDefaultSubobject<UBoxComponent>("Box");
	box->SetupAttachment(meshPlataforma);
}

// Called when the game starts or when spawned
void APlataformaCPP::BeginPlay()
{
	Super::BeginPlay();
	
	PosInicial = GetActorLocation();
}

// Called every frame
void APlataformaCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	tiempo += DeltaTime;
	if (tiempo >= 6.0f)
	{
		tiempo = 0.0f;
	}

	if (tiempo < 2.0f)
	{
		platf = tiempo / 2.0f;               
	}
	else if (tiempo < 3.0f)
	{
		platf = 1.0f; //espera en B            
	}
	else if (tiempo < 5.0f)
	{
		platf = 1.0f - (tiempo - 3.0f) / 2.0f; 
	}
	else
	{
		platf = 0.0f; //espera en A                      
	}

	// Movimiento de A a B  //
	FVector posActual = PosInicial + PosA;
	FVector posFinal = PosB + PosInicial;
	FVector nuevaPos = FMath::Lerp(posActual, posFinal, platf);
	this->SetActorLocation(nuevaPos);
}

