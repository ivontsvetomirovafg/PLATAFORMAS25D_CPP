// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCPP.h"

#include "AIController.h"
#include "MyCharacterCPP.h"
#include "SubManager.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/PawnSensingComponent.h"

// Sets default values
AEnemyCPP::AEnemyCPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>("PawnSensing");
	
	punchLeftCollider = CreateDefaultSubobject<USphereComponent>("Left punch");
	punchRightCollider = CreateDefaultSubobject<USphereComponent>("Right punch");
	
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules(EAttachmentRule::SnapToTarget, 
		EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, false);
	punchLeftCollider->AttachToComponent(GetMesh(), attachmentRules,"LeftHand");
	punchRightCollider->AttachToComponent(GetMesh(), attachmentRules,"RightHand");
	punchLeftCollider->SetSphereRadius(20);
	punchRightCollider->SetSphereRadius(20);
}

// Called when the game starts or when spawned
void AEnemyCPP::BeginPlay()
{
	Super::BeginPlay();
	DesactivateColliders();
	pawnSensing->OnSeePawn.AddDynamic(this, &AEnemyCPP::OnVerPawn);
	
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		aiController->ReceiveMoveCompleted.AddDynamic(this, &AEnemyCPP::OnMoveCompleted);
	}
	if (IsValid(punchLeftCollider) && IsValid(punchRightCollider))
	{
		punchLeftCollider->OnComponentBeginOverlap.AddDynamic(this, &AEnemyCPP::OnPunchBeginOverlap);
		punchRightCollider->OnComponentBeginOverlap.AddDynamic(this, &AEnemyCPP::OnPunchBeginOverlap);
	}
}

void AEnemyCPP::OnVerPawn(APawn* pawn)
 {
	if (death == true || isPunching == true)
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

void AEnemyCPP::Follow(AMyCharacterCPP* player)
{
	AAIController* aiController = Cast<AAIController>(GetController());
	if (IsValid(aiController))
	{
		horizontal = 600.0f;
		aiController->MoveToActor(player, 100.0f, false);
	}
}

// Called every frame
void AEnemyCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEnemyCPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyCPP::OnMoveCompleted(FAIRequestID aiID, EPathFollowingResult::Type result)
{
	if (result == EPathFollowingResult::Success)
	{
		horizontal = 0.0f;
		Combat();
	}
}

void AEnemyCPP::Combat()
{
	if (death == true || isPunching == true)
	{
		return;
	}

	isPunching = true;
	hasHit = false;

	float duration = 0.0f;
	if (IsValid(punchEnemyMontage))
	{
		duration = PlayAnimMontage(punchEnemyMontage);
	}

	/*if (IsValid(punchEnemySFX))
	{
		UGameplayStatics::PlaySoundAtLocation(this, punchEnemySFX, GetActorLocation());
	}*/

	GetWorld()->GetTimerManager().SetTimer(timer, this, &AEnemyCPP::EndPunch, duration + attackCooldown);
}

void AEnemyCPP::EndPunch()
{
	isPunching = false; 
}

void AEnemyCPP::OnPunchBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	if (isPunching == false || hasHit == true)
	{
		return;
	}
	
	AMyCharacterCPP* player = Cast<AMyCharacterCPP>(otherActor);
	if (IsValid(player))
	{		
		USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
		if (IsValid(audioManager) && IsValid(punchEnemySFX))
		{
			audioManager->PlaySound(punchEnemySFX);
		}
		player->TakeDamg(damage);	

		hasHit = true;
	}
}

void AEnemyCPP::ActivateColliders()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AEnemyCPP::DesactivateColliders()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemyCPP::TakeDamg(float _damage)
{	
	if (death == true)
	{
		return;
	}
	
	DesactivateColliders(); 

	life -= _damage;
	
	if (life <= 0)
	{
		death = true;

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		if (IsValid(hitEnemyMontage))
		{
			StopAnimMontage(hitEnemyMontage);
		}
		
		if (IsValid(punchEnemyMontage))
		{
			StopAnimMontage(punchEnemyMontage);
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
	else
	{
		//hit
		if (IsValid(hitEnemyMontage))
		{
			PlayAnimMontage(hitEnemyMontage);
		}
	}
}




