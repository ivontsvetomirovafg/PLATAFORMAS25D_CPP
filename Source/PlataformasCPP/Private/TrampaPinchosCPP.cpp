// Fill out your copyright notice in the Description page of Project Settings.


#include "TrampaPinchosCPP.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "MyCharacterCPP.h"

// Sets default values
ATrampaPinchosCPP::ATrampaPinchosCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	staticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	SetRootComponent(staticMesh); 

	box = CreateDefaultSubobject<UBoxComponent>("Box");
	box->SetupAttachment(staticMesh);
}

// Called when the game starts or when spawned
void ATrampaPinchosCPP::BeginPlay()
{
	Super::BeginPlay();
	box->OnComponentBeginOverlap.AddDynamic(this, &ATrampaPinchosCPP::OnTrampaBeginOverlap);
}

void ATrampaPinchosCPP::OnTrampaBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* player = Cast<AMyCharacterCPP>(otherActor);
	if (!IsValid(player))
	{
		return;
	}
	
	player->TakeDamg(damage); 
}

// Called every frame
void ATrampaPinchosCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

