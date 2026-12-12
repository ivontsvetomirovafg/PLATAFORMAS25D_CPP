// Fill out your copyright notice in the Description page of Project Settings.


#include "WaterDieCPP.h"
#include "Components/BoxComponent.h"
#include "MyCharacterCPP.h"

// Sets default values
AWaterDieCPP::AWaterDieCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("trigger"));
	SetRootComponent(trigger);
}

// Called when the game starts or when spawned
void AWaterDieCPP::BeginPlay()
{
	Super::BeginPlay();
	trigger->OnComponentBeginOverlap.AddDynamic(this, &AWaterDieCPP::OnTriggerBeginOverlap);
}

void AWaterDieCPP::OnTriggerBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(otherActor);
	if (IsValid(prota))
	{
		prota->TakeDamg(100.0f, true);
	}
}

