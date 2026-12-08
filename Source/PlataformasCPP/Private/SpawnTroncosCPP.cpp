// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnTroncosCPP.h"
#include "Components/ArrowComponent.h"
#include "TroncosHorizontalCPP.h"
#include "TimerManager.h"

// Sets default values
ASpawnTroncosCPP::ASpawnTroncosCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	spawn = CreateDefaultSubobject<UArrowComponent>(TEXT("spawn"));
	SetRootComponent(spawn);
}

// Called when the game starts or when spawned
void ASpawnTroncosCPP::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorldTimerManager().SetTimer(timerSpawn, this, &ASpawnTroncosCPP::SpawnTronco, tiempoSpawn, true);
}

void ASpawnTroncosCPP::SpawnTronco()
{
	if (IsValid(troncoRodante))
	{
		GetWorld()->SpawnActor<ATroncosHorizontalCPP>(troncoRodante, spawn->GetComponentLocation(), spawn->GetComponentRotation());
	}
}

// Called every frame
void ASpawnTroncosCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

