// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MyCharacterCPP.h"
#include "SpawnAttack.h"
#include "GameFramework/Character.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Enemy2CPP.generated.h"

class AMyCharacterCPP;
class USphereComponent;
class UAnimMontage;
class USoundBase;

UCLASS()
class PLATAFORMASCPP_API AEnemy2CPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy2CPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	bool death = false;  
	bool attack;
	bool recibiendoHit = false;
	
	float life = 100;	
	float damage = 10;
	float horizontalEnemy2; 
	float attackCooldown = 2.5f;
	
	UPROPERTY(EditAnywhere)
	float attackDelay = 0.5f;
	
	UPROPERTY(EditAnywhere, Category = Variables)
	bool lvl2Enemy = false;
	
	UPROPERTY(EditAnywhere, Category = Components)
	TSubclassOf<ASpawnAttack> bolaAttack;
	
	FTimerHandle timer;
	
	// COMPONENTES //
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UPawnSensingComponent* pawnSensing;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USphereComponent* manoDisparo;
	
	// ANIMS //
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* attackEnemyMontage;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* hitEnemyMontage;
	
	// AUDIO //
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* attackEnemySFX; 
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* enemyDamageSFX;  
	
	// DETECTAR Y SEGUIR PLAYER //
	UFUNCTION()
	void OnVerPawn(APawn* pawn);
	
	UFUNCTION()
	void OnMoveCompleted(FAIRequestID aiID, EPathFollowingResult::Type result);	
	
	void Follow(AMyCharacterCPP* player);
	
	// ATAQUE //
	void Attack();
	void SpawnAttack();
	void EndAttack();
	void EndHit();
	
	void TakeDamg(float _damage);
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
