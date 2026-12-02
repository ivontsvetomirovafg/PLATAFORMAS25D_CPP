// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerCambioCamCPP.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "MyCharacterCPP.h"

// Sets default values
ATriggerCambioCamCPP::ATriggerCambioCamCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	collider = CreateDefaultSubobject<UBoxComponent>("Collider");
	SetRootComponent(collider);
	collider->SetBoxExtent(FVector(32.0f, 32.0f, 32.0f));
}

// Called when the game starts or when spawned
void ATriggerCambioCamCPP::BeginPlay()
{
	Super::BeginPlay();
	
	collider->OnComponentBeginOverlap.AddDynamic(this, &ATriggerCambioCamCPP::OnCamTriggerBeginOverlap);
}

// Called every frame
void ATriggerCambioCamCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATriggerCambioCamCPP::OnCamTriggerBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* player = Cast<AMyCharacterCPP>(otherActor);
	if (!IsValid(player))
	{
		return;
	}

	if (otherComponent != player->GetCapsuleComponent())
	{
		return;
	}

	if (player->anguloCamino == anguloAntes)
	{
		player->anguloCamino = nuevoAngulo;  // True
	}
	else
	{
		player->anguloCamino = anguloAntes;  // False
	}
	player->SetActorLocation(collider->GetComponentLocation());
}

