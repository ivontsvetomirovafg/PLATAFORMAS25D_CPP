// Fill out your copyright notice in the Description page of Project Settings.


#include "DiamondCPP.h"
#include "MyCharacterCPP.h"
#include "SubManager.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
ADiamondCPP::ADiamondCPP()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	collider = CreateDefaultSubobject<USphereComponent>("Collider");
	SetRootComponent(collider);
	collider->SetSphereRadius(50);

	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	mesh->SetupAttachment(collider);
}

// Called when the game starts or when spawned
void ADiamondCPP::BeginPlay()
{
	Super::BeginPlay();
	
	collider->OnComponentBeginOverlap.AddDynamic(this, &ADiamondCPP::OnDiamondBeginOverlap);
}

// Called every frame
void ADiamondCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	AddActorLocalRotation(FRotator(0.0f, rotationSpeed * DeltaTime, 0.0f));
}

void ADiamondCPP::OnDiamondBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* myCharacter = Cast<AMyCharacterCPP>(otherActor);
	if (!IsValid(myCharacter))
	{
		return;
	}

	if (otherComponent != myCharacter->GetCapsuleComponent())
	{
		return;
	}

	myCharacter->GetDiamond(); 
	
	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
	if (IsValid(audioManager) && IsValid(diamondSFX))
	{
		audioManager->PlaySound(diamondSFX);
	}
	Destroy(); 
}
