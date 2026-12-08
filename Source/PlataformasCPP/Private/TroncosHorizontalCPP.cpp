// Fill out your copyright notice in the Description page of Project Settings.


#include "TroncosHorizontalCPP.h"
#include "Components/StaticMeshComponent.h"
#include "MyCharacterCPP.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ATroncosHorizontalCPP::ATroncosHorizontalCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	meshTronco = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("meshTronco"));
	SetRootComponent(meshTronco);
}

// Called when the game starts or when spawned
void ATroncosHorizontalCPP::BeginPlay()
{
	Super::BeginPlay();
	
	meshTronco->OnComponentHit.AddDynamic(this, &ATroncosHorizontalCPP::TroncoHit);
}

void ATroncosHorizontalCPP::TroncoHit(UPrimitiveComponent* hitComponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, FVector normalImpulse, const FHitResult& hit)
{
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(otherActor);

	if (IsValid(prota))
	{
		if (prota->death == false)
		{
			prota->TakeDamg(20.0f);
			prota->DisableInput(UGameplayStatics::GetPlayerController(this, 0));
			prota->RecibirEmpuje(this);   
		}
	}
}

// Called every frame
void ATroncosHorizontalCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

