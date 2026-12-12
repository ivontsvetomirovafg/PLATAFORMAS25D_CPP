// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameOverWidgetCPP.h"
#include "MyUserWidgetCPP.h"
#include "GameFramework/Character.h"
#include "MyGameInstance.h" 
#include "PauseWidgetCPP.h"
#include "MyCharacterCPP.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UAnimMontage;
class USphereComponent;
class UAudioComponent;

UCLASS()
class PLATAFORMASCPP_API AMyCharacterCPP : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyCharacterCPP();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// VARIABLES //
	int combo = 0;
	int currentPunch = 0; //para ver en qué golpe está
	bool heavyPunching = false;
	float maxLife = 100.0f;
	
	bool jumping;		
	bool death;
	bool hitEnemy = false;
	float horizontal; 
	
	UPROPERTY(EditAnywhere, Category = Variables)
	float damage = 20;	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Movement)
	float anguloCamino = 0.0f; 
                      
	UPROPERTY(EditAnywhere, Category = Movement)
	float speed = 1.0f; 
	
	// TIMERS //
	FTimerHandle timer;
	FTimerHandle timerHit; 
	FTimerHandle timerReiniciar;
	FTimerHandle timerPunchSound;
	
	FTimerHandle timerLives;
	FTimerHandle timerLifeBar;
	FTimerHandle timerCoinsText;
	FTimerHandle timerDiamonds;
	
	// COMPONENTES // 
	UPROPERTY(EditAnywhere, Category = Components)
	UCameraComponent* Camera;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USpringArmComponent* springArm;
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchLeftCollider;
	
	UPROPERTY(EditAnywhere, Category = Components)
	USphereComponent* punchRightCollider;
	
	UPROPERTY(EditAnywhere, Category = Variables)
	float heavyDamage = 5.0f;
	
	// INPUTS // 
	UPROPERTY(EditAnywhere, Category = Input)
	UInputMappingContext* mappingContext;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* moveAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* jumpAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* punchAction;
	
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* heavyPunchAction;
	
	// PAUSE //
	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* pauseAction;
	
	UPROPERTY()
	UPauseWidgetCPP* pausePanel;

	bool pause = false;
	
	// ANIMS // 
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punch1Montage;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punch2Montage;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* punch3Montage;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* heavyAttack;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* hitMontage;
	UPROPERTY(EditAnywhere, Category = Animations)
	UAnimMontage* waterDie;
	
	// UI //
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UMyUserWidgetCPP> myUserWidgetCPPClass; //Esto es para un objeto que no existe en el mundo
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UGameOverWidgetCPP> gameOverWidgetClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UPauseWidgetCPP> pauseWidgetClass;
	
	UPROPERTY(EditAnywhere, Category = UI)
	UMyUserWidgetCPP* gameplayWidget; //Esto coge un objeto
	
	// AUDIO //
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* jumpSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* hitSFX;

	UPROPERTY(EditAnywhere, Category = Audio)
	TArray<USoundBase*> punchSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* airPunchSFX;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	float musicVolume = 0.8f;
	UPROPERTY(VisibleAnywhere, Category = Audio)
	UAudioComponent* musicComponent;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* music1;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* music2;
	
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* gameOverSFX;
	UPROPERTY(EditAnywhere, Category = Audio)
	USoundBase* waterSFX;
	
	// TRONCO //
	float alphaEmpuje = 0.0f;
	FTimerHandle timerEmpuje;
	UPROPERTY()
	AActor* troncoEmpuje;   

	void RecibirEmpuje(AActor* tronco);
	void DespuesEmpuje();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	void Move (const FInputActionValue& value);
	void StopMove();
	void Jumping (const FInputActionValue& value);
	void Punch (const FInputActionValue& value);
	void HeavyPunch (const FInputActionValue& value);
	void ContinueCombo();	
	void Pause (const FInputActionValue& value);;
	void EndHeavyPunch();
	//void StopJumping (const FInputActionValue& value);
	
	UFUNCTION()
	void OnPunchBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor, 
		UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult);
	
	void ActivateColliders();
	void DeactivateColliders();
	void TakeDamg(float _damage, bool water = false);
	void RecuperarInputs();
	void GetCoin();
	void GetDiamond();
	void ReiniciarPartida(); 
	void GameOver();
	
	void PlayPunchSound();
	void PlayAirPunchSound();
	void PunchDelaySFX();
};

