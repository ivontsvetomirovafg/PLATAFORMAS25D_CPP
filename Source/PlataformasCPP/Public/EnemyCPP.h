// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "EnemyCPP.generated.h"

class AMyCharacterCPP;
class UPawnSensingComponent;
class USphereComponent;
class UAnimMontage;
class USoundBase;

UCLASS()
class PLATAFORMASCPP_API AEnemyCPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	bool death = false;  
	bool isPunching = false;
	bool hasHit = false;
	
	float life = 100;
	float damage = 10;
	float horizontal; 
	float attackCooldown = 1.0f;
	
	FTimerHandle timer;
	
	// COMPONENTES //
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UPawnSensingComponent* pawnSensing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USphereComponent* punchLeftCollider;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USphereComponent* punchRightCollider;
	
	// ANIMS //
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punchEnemyMontage;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* hitEnemyMontage;
	
	// AUDIO //
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* punchEnemySFX; 
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* enemyDamageSFX;  
	
	// DETECTAR Y SEGUIR PLAYER //
	UFUNCTION()
	void OnVerPawn(APawn* pawn);
	
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID aiID, EPathFollowingResult::Type result);	
	
	void Follow(AMyCharacterCPP* player);

	// ATAQUE //
	void Combat();
	void EndPunch();
	
	UFUNCTION()
	void OnPunchBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	void ActivateColliders();
	void DesactivateColliders();	
	
	void TakeDamg(float _damage);
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};

