// Fill out your copyright notice in the Description page of Project Settings.


#include "TrampaTroncoCPP.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "MyCharacterCPP.h" 
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h" 

// Sets default values
ATrampaTroncoCPP::ATrampaTroncoCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	meshTronco = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("meshTronco"));
	RootComponent = meshTronco;

	colision = CreateDefaultSubobject<UBoxComponent>(TEXT("colision"));
	colision->SetupAttachment(meshTronco);
}

// Called when the game starts or when spawned
void ATrampaTroncoCPP::BeginPlay()
{
	Super::BeginPlay();
	
	colision->OnComponentBeginOverlap.AddDynamic(this, &ATrampaTroncoCPP::TroncoBeginOverlap);
	//hacer anim de tronco
}

// Called every frame
void ATrampaTroncoCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATrampaTroncoCPP::TroncoBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(otherActor);

	if (IsValid (prota))
	{
		if (prota->Muerto)
		{
			return;
		}
		prota->TakeDamage(20.0f, false);
		prota->DisableInput(UGameplayStatics::GetPlayerController(this, 0));
		alpha = 0.0f;
		DesplazarPlayer();
	}
}

// TODO LO QUE QUEDA //

void ATrampaTroncoCPP::DesplazarPlayer()
{
	// Cast al jugador (como no guardamos AsProta, lo sacamos otra vez)
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(UGameplayStatics::GetPlayerCharacter(this, 0));

	if (prota)
	{
		// Set Alpha = Alpha + 0.2
		alpha = alpha + 0.2f;

		// Get Actor Location (A del Lerp)
		FVector posActual = prota->GetActorLocation();

		// Make Vector: X + 50, mismas Y y Z (B del Lerp)
		FVector posFinal = FVector(posActual.X + 50.0f, posActual.Y, posActual.Z);

		// Lerp (Vector)
		FVector nuevaPos = FMath::Lerp(posActual, posFinal, alpha);

		// Set Actor Location
		prota->SetActorLocation(nuevaPos);

		// Delay 0.02: pasado ese tiempo se ejecuta DespuesDelay
		GetWorldTimerManager().SetTimer(timerDesplazar, this, &ATrampaTroncoCPP::DespuesDelay, 0.02f, false);
	}
}

void ATrampaTroncoCPP::DespuesDelay()
{
	// Branch: Alpha < 1.0
	if (alpha < 1.0f)
	{
		// True: vuelve a llamarse (Desplazar Player, target self)
		DesplazarPlayer();
	}
	else
	{
		// False: segundo Branch con "Muerto"
		AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(UGameplayStatics::GetPlayerCharacter(this, 0));

		if (prota)
		{
			// Solo seguimos por la salida False, o sea, si NO está muerto
			if (!prota->Muerto)
			{
				// Enable Input
				prota->EnableInput(UGameplayStatics::GetPlayerController(this, 0));
			}
		}
	}
}

