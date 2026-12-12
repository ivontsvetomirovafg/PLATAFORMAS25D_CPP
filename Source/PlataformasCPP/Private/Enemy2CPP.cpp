// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy2CPP.h"

#include "AIController.h"
#include "MyCharacterCPP.h"
#include "SpawnAttack.h"
#include "SubManager.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/PawnSensingComponent.h"
#include "SpawnAttack.h"

// Sets default values
AEnemy2CPP::AEnemy2CPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>("PawnSensing");
	
	manoDisparo = CreateDefaultSubobject<USphereComponent>("ManoDisparo");
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules(EAttachmentRule::SnapToTarget,
	EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, false);
	manoDisparo->AttachToComponent(GetMesh(), attachmentRules, "R_wrist_s");
	manoDisparo->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	manoDisparo->SetSphereRadius(0.5);
}

// Called when the game starts or when spawned
void AEnemy2CPP::BeginPlay()
{
	Super::BeginPlay();
	pawnSensing->OnSeePawn.AddDynamic(this, &AEnemy2CPP::OnVerPawn);
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		aiController->ReceiveMoveCompleted.AddDynamic(this, &AEnemy2CPP::OnMoveCompleted);
	}
}

void AEnemy2CPP::OnVerPawn(APawn* pawn)
{
	if (death == true || attack == true)
	{
		return;
	}
	
	AMyCharacterCPP* player = Cast<AMyCharacterCPP>(pawn);
 	
	if (!IsValid(player) || player->death == true)
	{
		return;
	}

	Follow(player);
}

void AEnemy2CPP::Follow(AMyCharacterCPP* player)
{
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		horizontalEnemy2 = 600.0f;
		aiController->MoveToActor(player, 600.0f, false);
	}
}

void AEnemy2CPP::OnMoveCompleted(FAIRequestID aiID, EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		horizontalEnemy2 = 0.0f;
		Attack();
	}
}

void AEnemy2CPP::Attack()
{
	if (death == true || attack == true)
	{
		return;
	}

	attack = true;
	
	float duration = 0.0f;
	if (IsValid(attackEnemyMontage))
	{
		duration = PlayAnimMontage(attackEnemyMontage);
	}
	
	/*if (IsValid(attackEnemySFX))
	{
		UGameplayStatics::PlaySoundAtLocation(this, attackEnemySFX, GetActorLocation());
	}*/

	GetWorld()->GetTimerManager().SetTimer(timer, this, &AEnemy2CPP::SpawnAttack, attackDelay);
}

void AEnemy2CPP::SpawnAttack()
{
	if (death == true || recibiendoHit == true)
	{
		return;
	}
	
	ASpawnAttack* bolaInstanciada = GetWorld()-> SpawnActor <ASpawnAttack> (bolaAttack, manoDisparo->GetComponentLocation(), manoDisparo->GetComponentRotation());
	if (IsValid(bolaInstanciada))
	{
		bolaInstanciada->lvl2 = lvl2Enemy; //Set Lvl2 de la bola
	}
	GetWorld()->GetTimerManager().SetTimer(timer, this, &AEnemy2CPP::EndAttack, attackCooldown);
	
	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
	if (IsValid(audioManager) && IsValid(attackEnemySFX))
	{
		audioManager->PlaySound(attackEnemySFX);
	}
}

void AEnemy2CPP::EndAttack()
{
	attack = false;
}

void AEnemy2CPP::EndHit()
{
	recibiendoHit = false;
	attack = false;
}

void AEnemy2CPP::TakeDamg(float _damage)
{
	if (death == true)
	{
		return;
	}
	
	life -= _damage;
	recibiendoHit = true;
	
	if (life <= 0)
	{
		death = true;

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		if (IsValid(hitEnemyMontage))
		{
			StopAnimMontage(hitEnemyMontage);
		}
		
		if (IsValid(attackEnemyMontage))
		{
			StopAnimMontage(attackEnemyMontage);
		}
		
		USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
		if (IsValid(audioManager) && IsValid(enemyDamageSFX))
		{
			audioManager->PlaySound(enemyDamageSFX);
		}
		//UGameplayStatics::PlaySoundAtLocation(this, enemyDamageSFX, GetActorLocation());

		AAIController* aiController = Cast<AAIController>(GetController());
		if (IsValid(aiController))
		{
			aiController->StopMovement();
		}
	}
	else if (IsValid(hitEnemyMontage))
	{
		GetWorld()->GetTimerManager().ClearTimer(timer); // cancela el ataque pendiente
		float tiempo = PlayAnimMontage(hitEnemyMontage);
		GetWorld()->GetTimerManager().SetTimer(timer, this, &AEnemy2CPP::EndHit, tiempo);
	}
	else
	{
		recibiendoHit = false;
	}
}

// Called every frame
void AEnemy2CPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemy2CPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

