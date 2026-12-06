// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnAttack.h"

#include "MyCharacterCPP.h"
#include "Components/SceneComponent.h"
#include "NiagaraComponent.h"
#include "Components/SphereComponent.h"

// Sets default values
ASpawnAttack::ASpawnAttack()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	collider = CreateDefaultSubobject<USphereComponent>("Coll");
	RootComponent = collider;   

	mesh = CreateDefaultSubobject<UNiagaraComponent>("Niagara");
	mesh->SetupAttachment(collider);   
}

// Called when the game starts or when spawned
void ASpawnAttack::BeginPlay()
{
	Super::BeginPlay();
	collider->OnComponentBeginOverlap.AddDynamic(this, &ASpawnAttack::OnDamageBeginOverlap);
}

// Called every frame
void ASpawnAttack::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector location = GetActorLocation(); // Get Actor Location

	if (lvl2 == false)
	{
		location.X += speed * DeltaTime;     
	}
	else
	{
		location.Y += speed * -1 * DeltaTime;  
	}

	SetActorLocation(location);          
}

void ASpawnAttack::OnDamageBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AMyCharacterCPP* player = Cast<AMyCharacterCPP>(otherActor);
	if (IsValid(player))
	{
		player->TakeDamg(damage);
		Destroy();	
	}
}
