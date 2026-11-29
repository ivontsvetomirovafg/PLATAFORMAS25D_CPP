// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacterCPP.h"

#include "EnemyCPP.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "DSP/BufferDiagnostics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimMontage.h"
#include "MyGameInstance.h"
#include "SubManager.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/SpringArmComponent.h"
//#include "EnhancedLocalPlayerSubsystem.h"

// Sets default values
AMyCharacterCPP::AMyCharacterCPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	springArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	springArm->SetupAttachment(RootComponent);
	springArm->TargetArmLength = 500.0f; 

	Camera = CreateDefaultSubobject<UCameraComponent>("Camera"); //creas la cam
	Camera->SetupAttachment(springArm, USpringArmComponent::SocketName); //esto le indica dónde queremos la cam. 
	GetCharacterMovement()->bConstrainToPlane = true; //para el Plane Constrain del tick

	
	punchLeftCollider = CreateDefaultSubobject<USphereComponent>("Left punch");
	punchRightCollider = CreateDefaultSubobject<USphereComponent>("Right punch");
	
	const FAttachmentTransformRules attachmentRules = FAttachmentTransformRules(EAttachmentRule::SnapToTarget, 
		EAttachmentRule::SnapToTarget, EAttachmentRule::KeepWorld, false);
	punchLeftCollider->AttachToComponent(GetMesh(), attachmentRules,"LeftHand");
	punchRightCollider->AttachToComponent(GetMesh(), attachmentRules,"RightHand");
	punchLeftCollider->SetSphereRadius(20);
	punchRightCollider->SetSphereRadius(20);

	//para empezar desactivados
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void AMyCharacterCPP::BeginPlay()
{
	Super::BeginPlay();
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!IsValid(playerController))
	{
		return;
	}
	
	UEnhancedInputLocalPlayerSubsystem* subsystem = 
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer());
	
	if (!IsValid(subsystem))
	{
		return;
	}
	subsystem->AddMappingContext(mappingContext, 0);
	
	//DEBUG
	//UE_LOG(LogTemp, Log, TEXT("Antonio va a pescar")); --> Log de consola
	GEngine->AddOnScreenDebugMessage(-1,10.0f,FColor::Red,TEXT("BeginPlay del player"));
	
	if (IsValid(punchLeftCollider) && IsValid(punchRightCollider))
	{
		punchLeftCollider->OnComponentBeginOverlap.AddDynamic(this, &AMyCharacterCPP::OnPunchBeginOverlap);
		punchRightCollider->OnComponentBeginOverlap.AddDynamic(this, &AMyCharacterCPP::OnPunchBeginOverlap);
	}
	
	gameplayWidget = CreateWidget<UMyUserWidgetCPP>(playerController, myUserWidgetCPPClass);
	if (IsValid(gameplayWidget))
	{
		gameplayWidget->AddToViewport();
		
		GetWorld()->GetTimerManager().SetTimer(timerLifeBar, gameplayWidget, &UMyUserWidgetCPP::UpdateLifeBar, 0.2f);
		GetWorld()->GetTimerManager().SetTimer(timerCoinsText, gameplayWidget, &UMyUserWidgetCPP::UpdateCoinsText, 0.2f);
		
		//gameplayWidget->UpdateLifeBar();
		//gameplayWidget->UpdateCoinsText();
	}
}

// Called every frame
void AMyCharacterCPP::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GetCharacterMovement()->IsFalling()==false)
	{
		jumping = false;
	}
	//Revisar (update + movimiento giro)
    springArm->SetWorldRotation(FRotator(0.0f, anguloCamino - 90.0f, 0.0f));

    const FRotator pathRotation(0.0f, anguloCamino, 0.0f);
    const FVector planeNormal = pathRotation.RotateVector(FVector::RightVector);
    GetCharacterMovement()->SetPlaneConstraintNormal(planeNormal);
}

// Called to bind functionality to input
void AMyCharacterCPP::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* enhancedComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!IsValid(enhancedComponent))
	{
		return;
	}
	enhancedComponent->BindAction(moveAction, ETriggerEvent::Triggered, this, &AMyCharacterCPP::Move); //Bind --> Relaciona el input action con nuestro método. 
	enhancedComponent->BindAction(moveAction, ETriggerEvent::Completed, this, &AMyCharacterCPP::StopMove);
	enhancedComponent->BindAction(jumpAction, ETriggerEvent::Started, this, &AMyCharacterCPP::Jumping);
	//enhancedComponent->BindAction(jumpAction, ETriggerEvent::Completed, this, &AMyCharacterCPP::StopJumping);
	enhancedComponent->BindAction(punchAction, ETriggerEvent::Started, this, &AMyCharacterCPP::Punch);
	enhancedComponent->BindAction(pauseAction, ETriggerEvent::Started, this, &AMyCharacterCPP::Pause);
}

void AMyCharacterCPP::Move(const FInputActionValue& value)
{
	horizontal = value.Get<float>();
    if (combo >= 1)
    {
        return;
    }

    // Make Rotator + Get Forward Vector
    const FRotator pathRotation(0.0f, anguloCamino, 0.0f); 
    const FVector pathDirection = pathRotation.Vector();

    AddMovementInput(pathDirection * horizontal, speed);

    if (horizontal < 0)
    {
        GetMesh()->SetRelativeRotation(FRotator(0.0f, anguloCamino - 270.0f, 0.0f));
    }
    else if (horizontal > 0)
    {
        GetMesh()->SetRelativeRotation(FRotator(0.0f, anguloCamino - 90.0f, 0.0f));
    }
}

void AMyCharacterCPP::StopMove()
{
	horizontal = 0;
}

void AMyCharacterCPP::Jumping(const FInputActionValue& value)
{
	if (combo >= 1 || !CanJump())
	{
		return;
	}

	Jump();
	jumping = true;

	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
	if (IsValid(audioManager) && IsValid(jumpSFX))
	{
		audioManager->PlaySound(jumpSFX);
	}
}

/*void AMyCharacterCPP::StopJumping(const FInputActionValue& value)
{
	GEngine->AddOnScreenDebugMessage(-1,10.0f,FColor::Red,TEXT("StopJumping"));
	jumping = false;
}*/

void AMyCharacterCPP::Punch(const FInputActionValue& value)
{
	if (jumping == true)
	{
		return;
	}
	if (!IsValid(punch1Montage))
	{
		return;
	}
	combo += 1;
	
	if (combo == 1)
	{
		PlayAnimMontage(punch1Montage);
		GetWorld()->GetTimerManager().SetTimer(timer,this,&AMyCharacterCPP::ContinueCombo, 
			punch1Montage->GetPlayLength());
	}
}

void AMyCharacterCPP::ContinueCombo()
{
	if (death == true)
	{
		return;
	}

	if (combo <= currentPunch)
	{
		combo = 0;
		currentPunch = 0;
		return;
	}
	currentPunch += 1;

	switch (currentPunch)
	{
		if (IsValid(punch2Montage))
		{
			PlayAnimMontage(punch2Montage);
			GetWorld()->GetTimerManager().SetTimer(timer,this,&AMyCharacterCPP::ContinueCombo,
			punch2Montage->GetPlayLength());
		}
		else
		{
			combo = 0;
			currentPunch = 0;
		}
			break;
		
		case 3:
		if (IsValid(punch3Montage))
		{
			PlayAnimMontage(punch3Montage);
			GetWorld()->GetTimerManager().SetTimer(timer,this,&AMyCharacterCPP::ContinueCombo,
				punch3Montage->GetPlayLength());
		}
		else
		{
			combo = 0;
			currentPunch = 0;
		}
			break;
		
		default:
		combo = 0;
		currentPunch = 0;
			break;
	}
}

void AMyCharacterCPP::Pause(const FInputActionValue& value)
{
	//pendiente
}

void AMyCharacterCPP::OnPunchBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
	UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	AEnemyCPP* enemy = Cast<AEnemyCPP>(otherActor);
	if (IsValid(enemy))
	{
		enemy->TakeDamage(damage);
	}
}

void AMyCharacterCPP::ActivateColliders()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AMyCharacterCPP::DeactivateColliders()
{
	punchLeftCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	punchRightCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMyCharacterCPP::TakeDamg(float _damage)
{
	if (death == true)
	{
		return; 
	}

	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (!IsValid(myGameInstance))
	{
		return;
	}
	myGameInstance->life -= _damage;
	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();

	if (IsValid(audioManager) && IsValid(hitSFX))
	{
    	audioManager->PlaySound(hitSFX);
	}

	GetWorld()->GetTimerManager().ClearTimer(timer);
	combo = 0;
	currentPunch = 0;
	DeactivateColliders();
	
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (IsValid(playerController))
	{
		DisableInput(playerController);
	}
	
	if (myGameInstance->life <= 0)
	{
		death = true;
		//UI de gameOver
	}
	else if (IsValid(hitMontage))
	{
		//hit
		PlayAnimMontage(hitMontage);
		GetWorld()->GetTimerManager().SetTimer(timer,this,&AMyCharacterCPP::RecuperarInputs, hitMontage->GetPlayLength());
	}
	else
	{
		RecuperarInputs(); 
	}

	if (IsValid(gameplayWidget))
	{
		gameplayWidget->UpdateLifeBar();
	}
}

void AMyCharacterCPP::RecuperarInputs()
{
	APlayerController* playerController = Cast<APlayerController>(Controller);
	EnableInput(playerController);
}

void AMyCharacterCPP::GetCoin()
{
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (!IsValid(myGameInstance))
	{
		return;
	}
	myGameInstance->coleccionable ++;

	if (IsValid(gameplayWidget))
	{
		gameplayWidget->UpdateCoinsText();
	}
}




