// Fill out your copyright notice in the Description page of Project Settings.


#include "TrampaTroncoCPP.h"
#include "Components/StaticMeshComponent.h"
#include "MyCharacterCPP.h" 
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h" 
#include "Components/CapsuleComponent.h"
#include "Components/TimelineComponent.h"


// Sets default values
ATrampaTroncoCPP::ATrampaTroncoCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	meshTronco = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("meshTronco"));
	SetRootComponent(meshTronco); 

	colision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("colision"));
	colision->SetupAttachment(meshTronco);
	colision->SetCapsuleSize(60.0f, 117.0f); 
}

// Called when the game starts or when spawned
void ATrampaTroncoCPP::BeginPlay()
{
	Super::BeginPlay();
	
	prota = Cast<AMyCharacterCPP>(UGameplayStatics::GetPlayerCharacter(this, 0));
	colision->OnComponentBeginOverlap.AddDynamic(this, &ATrampaTroncoCPP::TroncoBeginOverlap);
	
	// ANIM TRONCO //
	PosInicial = GetActorLocation(); 
}

// Called every frame
void ATrampaTroncoCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Movimiento de A a B //
	FVector posActual = PosInicial + PosA;
	FVector posFinal = PosB + PosInicial; 
	FVector nuevaPos = FMath::Lerp(posActual, posFinal, tronco);
	this->SetActorLocation(nuevaPos);
	
	tronco += DeltaTime * velocidad; 
	if (tronco >= 1)
	{
		tronco = 1.0f;
		velocidad = velocidad * -1.0f;
	}
	else if (tronco <= 0)
	{
		tronco = 0.0f;
		velocidad = velocidad * -1.0f;  
	}
	
	// Giro 360
	rotacionTronco += DeltaTime * velocidadGiro;
	
	FRotator rotacion = this->GetActorRotation();
	rotacion.Yaw = rotacionTronco;
	this->SetActorRotation(rotacion);
}

void ATrampaTroncoCPP::TroncoBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	if (!IsValid(prota) || otherComponent != prota->GetCapsuleComponent())
	{
		return;
	}

	if (prota->death || golpeando)
	{
		return;
	}

	golpeando = true;
	prota->TakeDamg(20.0f);
	prota->DisableInput(UGameplayStatics::GetPlayerController(this, 0));
	alpha = 0.0f;
	DesplazarPlayer();
}

void ATrampaTroncoCPP::DesplazarPlayer()
{
	if (IsValid (prota))
	{
		alpha = alpha + 0.2f;
		
		FVector posActual = prota->GetActorLocation();
		FVector posFinal = FVector(posActual.X + 50.0f, posActual.Y, posActual.Z);
		FVector nuevaPos = FMath::Lerp(posActual, posFinal, alpha); // Lerp (Vector)
		
		prota->SetActorLocation(nuevaPos); // Set Actor Location
		GetWorldTimerManager().SetTimer(timerDesplazar, this, &ATrampaTroncoCPP::DespuesDelay, 0.02f, false);
	}
}

void ATrampaTroncoCPP::DespuesDelay()
{
	if (alpha < 1.0f)
	{
		DesplazarPlayer();
	}
	else
	{
		golpeando = false;
		if (IsValid (prota))
		{
			if (!prota->death)
			{
				prota->EnableInput(UGameplayStatics::GetPlayerController(this, 0));
			}
		}
	}
}

