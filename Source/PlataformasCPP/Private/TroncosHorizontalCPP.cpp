// Fill out your copyright notice in the Description page of Project Settings.


#include "TroncosHorizontalCPP.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "MyCharacterCPP.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ATroncosHorizontalCPP::ATroncosHorizontalCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	meshTronco = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("meshTronco"));
	SetRootComponent(meshTronco);
	meshTronco->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.6f));
	meshTronco->SetRelativeRotation(FRotator(90.0f, 90.0f, 0.0f));  

	colision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("colision"));
	colision->SetupAttachment(meshTronco);
	colision->SetCapsuleSize(60.0f, 117.0f);
	colision->SetRelativeRotation(FRotator(90.0f, 90.0f, 0.0f));  
}

// Called when the game starts or when spawned
void ATroncosHorizontalCPP::BeginPlay()
{
	Super::BeginPlay();
	
	colision->OnComponentBeginOverlap.AddDynamic(this, &ATroncosHorizontalCPP::TroncoBeginOverlap);
	SetLifeSpan(2.8f);
}

void ATroncosHorizontalCPP::TroncoBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* prota = Cast<AMyCharacterCPP>(otherActor);

	if (!IsValid(prota) || otherComponent != prota->GetCapsuleComponent())
	{
		return;
	}

	if (prota->death == false)
	{
		prota->TakeDamg(20.0f);
		prota->DisableInput(UGameplayStatics::GetPlayerController(this, 0));
		prota->RecibirEmpuje(this);
	}
	Destroy();
}

// Called every frame
void ATroncosHorizontalCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
