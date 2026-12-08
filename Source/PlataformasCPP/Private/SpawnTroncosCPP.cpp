// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnTroncosCPP.h"
#include "Components/ArrowComponent.h"
#include "ATroncosHorizontalCPP.h"
#include "TimerManager.h"

// Sets default values
ASpawnTroncosCPP::ASpawnTroncosCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	spawn = CreateDefaultSubobject<UArrowComponent>(TEXT("spawn"));
	spawn->SetupAttachment(spawn);
}

// Called when the game starts or when spawned
void ASpawnTroncosCPP::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorldTimerManager().SetTimer(timerSpawn, this, &ATriggerTroncosCPP::SpawnTronco, tiempoSpawn, true);
}

void ATriggerTroncosCPP::SpawnTronco()
{
	if (IsValid(troncoRodante))
	{
		ATroncoRodanteCPP* troncoInstanciado = GetWorld()->SpawnActor<ATroncoRodanteCPP>(troncoRodante, spawn->GetComponentLocation(), spawn->GetComponentRotation());
	}
}

// Called every frame
void ASpawnTroncosCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

