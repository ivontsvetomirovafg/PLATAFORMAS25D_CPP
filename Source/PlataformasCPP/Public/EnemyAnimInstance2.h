// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyCPP.h"
#include "Animation/AnimInstance.h"
#include "EnemyAnimInstance2.generated.h"

/**
 * 
 */
UCLASS()
class PLATAFORMASCPP_API UEnemyAnimInstance2 : public UAnimInstance
{
	GENERATED_BODY()
	
public: 	
	AEnemy2CPP* enemy;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float horizontalEnemy2;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool die;
	
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; 
	
	virtual void NativeInitializeAnimation() override; 
};
