// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAnimInstance2.h"

void UEnemyAnimInstance2::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if (IsValid(enemy))
	{
		horizontalEnemy2 = FMath::Abs(enemy->horizontalEnemy2);
		die = enemy-> death; 
	}
}

void UEnemyAnimInstance2::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();	
	enemy = Cast<AEnemy2CPP>(TryGetPawnOwner());
}
