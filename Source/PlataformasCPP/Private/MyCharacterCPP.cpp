// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacterCPP.h"

#include "Enemy2CPP.h"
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
#include "Components/AudioComponent.h"
//#include "EnhancedLocalPlayerSubsystem.h"

// Sets default values
AMyCharacterCPP::AMyCharacterCPP()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	springArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	springArm->SetupAttachment(RootComponent);
	springArm->TargetArmLength = 600.0f; 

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
	
	musicComponent = CreateDefaultSubobject<UAudioComponent>("Music");
	musicComponent->SetupAttachment(RootComponent);
	musicComponent->bAutoActivate = false;
	//musicComponent->bAllowSpatialization = false; 
}

// Called when the game starts or when spawned
void AMyCharacterCPP::BeginPlay()
{
	Super::BeginPlay();
	DeactivateColliders();
	
	if (IsValid(musicComponent))
	{	
		musicComponent->SetVolumeMultiplier(musicVolume);
		FString levelName = UGameplayStatics::GetCurrentLevelName(this);
		if (levelName == "Lvl1" && IsValid(music1))
		{
			musicComponent->SetSound(music1);
			musicComponent->Play();
		}
		else if (levelName == "Lvl2" && IsValid(music2))
		{
			musicComponent->SetSound(music2);
			musicComponent->Play();
		}
	}
	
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
	//GEngine->AddOnScreenDebugMessage(-1,10.0f,FColor::Red,TEXT("BeginPlay del player"));
	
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
		GetWorld()->GetTimerManager().SetTimer(timerDiamonds, gameplayWidget, &UMyUserWidgetCPP::UpdateDiamonds, 0.2f);
		GetWorld()->GetTimerManager().SetTimer(timerLives, gameplayWidget, &UMyUserWidgetCPP::UpdateLives, 0.2f);   

		gameplayWidget->UpdateLifeBar();
		gameplayWidget->UpdateCoinsText();
		gameplayWidget->UpdateDiamonds();
		gameplayWidget->UpdateLives();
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
	enhancedComponent->BindAction(heavyPunchAction, ETriggerEvent::Started, this, &AMyCharacterCPP::HeavyPunch);
	enhancedComponent->BindAction(pauseAction, ETriggerEvent::Started, this, &AMyCharacterCPP::Pause);
}

void AMyCharacterCPP::Move(const FInputActionValue& value)
{
	horizontal = value.Get<float>();
    if (combo >= 1 || heavyPunching == true)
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
	if (combo >= 1 || heavyPunching == true || jumping == true || !CanJump())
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
	if (jumping == true || heavyPunching == true)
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
		currentPunch = 1;
		PlayAnimMontage(punch1Montage);
		PunchDelaySFX();
		GetWorld()->GetTimerManager().SetTimer(timer,this,&AMyCharacterCPP::ContinueCombo, 
			punch1Montage->GetPlayLength());
	}
}

void AMyCharacterCPP::HeavyPunch(const FInputActionValue& value)
{
	if (jumping == true || combo >= 1 || heavyPunching == true || death == true)
	{
		return;
	}
	
	if (!IsValid(heavyAttack))
	{
		return;
	}

	heavyPunching = true;
	PlayAnimMontage(heavyAttack);
	PunchDelaySFX();
	GetWorld()->GetTimerManager().SetTimer(timer, this, &AMyCharacterCPP::EndHeavyPunch,
		heavyAttack->GetPlayLength());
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
		case 2:
		if (IsValid(punch2Montage))
		{
			PlayAnimMontage(punch2Montage);
			PunchDelaySFX();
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
			PunchDelaySFX();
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

void AMyCharacterCPP::EndHeavyPunch()
{
	heavyPunching = false;
}

void AMyCharacterCPP::OnPunchBeginOverlap(UPrimitiveComponent* overlappedCOmponent, AActor* otherActor,
                                          UPrimitiveComponent* otherComponent, int otherBodyIndex, bool fromSweep, const FHitResult& sweepResult)
{
	float DamageTotal = damage;
	if (heavyPunching == true)
	{
		DamageTotal += heavyDamage;
	}
	
	AEnemyCPP* enemy = Cast<AEnemyCPP>(otherActor);
	if (IsValid(enemy))
	{
		enemy->TakeDamg(DamageTotal);
	}
	
	AEnemy2CPP* enemy2 = Cast<AEnemy2CPP>(otherActor);
	if (IsValid(enemy2))
	{
		enemy2->TakeDamg(DamageTotal);
	}
	
	if ((IsValid(enemy) || IsValid(enemy2)) && !hitEnemy)
	{
		hitEnemy = true;
		PlayPunchSound();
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

void AMyCharacterCPP::TakeDamg(float _damage, bool water)
{
	if (death == true)
	{
		return;
	}

	GetWorld()->GetTimerManager().ClearTimer(timer);
	combo = 0;
	currentPunch = 0;
	heavyPunching = false;
	DeactivateColliders();
	
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(myGameInstance))
	{
		if (water == true)
		{
			myGameInstance->life = 0.0f; 
		}
		else
		{
			myGameInstance->life -= _damage;
		}
		
		if (IsValid(gameplayWidget))
		{
			gameplayWidget->UpdateLifeBar();
		}

		if (myGameInstance->life <= 0)
		{
			death = true;
			DisableInput(UGameplayStatics::GetPlayerController(this, 0));
			float esperaReinicio = 3.0f;
			
			if (water == true)
			{
				esperaReinicio = 1.3f; 

				springArm->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform); 
				GetCharacterMovement()->StopMovementImmediately();
				GetCharacterMovement()->GravityScale = 0.09f; 

				if (IsValid(waterDie))
				{
					PlayAnimMontage(waterDie);
				}

				USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
				if (IsValid(audioManager) && IsValid(waterSFX))
				{
					audioManager->PlaySound(waterSFX);
				}
			}
			
			myGameInstance->lives -= 1;
			
			if (IsValid(gameplayWidget))
			{
				gameplayWidget->UpdateLives();
			}
			
			if (myGameInstance->lives <= 0)
			{
				GameOver();
			}
			else
			{
				GetWorld()->GetTimerManager().SetTimer(timerReiniciar, this, &AMyCharacterCPP::ReiniciarPartida, esperaReinicio);
			}
		}
		else if (IsValid(hitMontage))
		{
			DisableInput(UGameplayStatics::GetPlayerController(this, 0));
			float tiempo = PlayAnimMontage(hitMontage); // duración del montage
			GetWorld()->GetTimerManager().SetTimer(timer, this, &AMyCharacterCPP::RecuperarInputs, tiempo);
		}
		else
		{
			RecuperarInputs();
		}
	}

	if (water == false)
	{
		USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
		if (IsValid(audioManager) && IsValid(hitSFX))
		{
			audioManager->PlaySound(hitSFX);
		}
	}
}

void AMyCharacterCPP::RecuperarInputs()
{
	APlayerController* playerController = Cast<APlayerController>(Controller);
	EnableInput(playerController);
}

void AMyCharacterCPP::ReiniciarPartida()
{
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (IsValid(myGameInstance))
	{
		myGameInstance->life = 100.0f; 
		myGameInstance->diamantes = 0;    
		myGameInstance->coleccionable = 0;
		death = false;

		// Get Current Level Name + Open Level
		UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
	}
}

void AMyCharacterCPP::GameOver()
{
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!IsValid(playerController))
	{
		return;
	}
	
	if (IsValid(musicComponent))
	{
		musicComponent->Stop();
	}

	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
	if (IsValid(audioManager) && IsValid(gameOverSFX))
	{
		audioManager->PlaySound(gameOverSFX);
	}
	
	if (IsValid(gameOverWidgetClass))
	{
		UGameOverWidgetCPP* gameOverWidget = CreateWidget<UGameOverWidgetCPP>(playerController, gameOverWidgetClass);
		if (IsValid(gameOverWidget))
		{
			gameOverWidget->AddToViewport();
		}
	}
	playerController->bShowMouseCursor = true;
}

void AMyCharacterCPP::PlayPunchSound()
{
	if (!punchSFX.IsValidIndex(currentPunch - 1))
	{
		return;
	}

	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
	if (IsValid(audioManager) && IsValid(punchSFX[currentPunch - 1]))
	{
		audioManager->PlaySound(punchSFX[currentPunch - 1]);
	}
}

void AMyCharacterCPP::PlayAirPunchSound()
{
	if (hitEnemy == true || death == true)
	{
		return;
	}

	USubManager* audioManager = GetGameInstance()->GetSubsystem<USubManager>();
	if (IsValid(audioManager) && IsValid(airPunchSFX))
	{
		audioManager->PlaySound(airPunchSFX);
	}
}

void AMyCharacterCPP::PunchDelaySFX()
{
	hitEnemy = false;
	GetWorld()->GetTimerManager().SetTimer(timerPunchSound, this, &AMyCharacterCPP::PlayAirPunchSound, 0.5f);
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
void AMyCharacterCPP::GetDiamond()
{
	UMyGameInstance* myGameInstance = Cast<UMyGameInstance>(GetGameInstance());
	if (!IsValid(myGameInstance))
	{
		return;
	}

	myGameInstance->life = maxLife;  
	myGameInstance->diamantes ++;  

	if (IsValid(gameplayWidget))
	{
		gameplayWidget->UpdateLifeBar();    
		gameplayWidget->UpdateDiamonds();  
	}
}

void AMyCharacterCPP::Pause(const FInputActionValue& value)
{
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!IsValid(playerController))
	{
		return; 
	}

	if (pause == true) 
	{
		if (IsValid(pausePanel))
		{
			pausePanel->RemoveFromParent(); 
		}

		pause = false;
		UGameplayStatics::SetGamePaused(GetWorld(), false);   // El juego vuelve a correr
		playerController->SetInputMode(FInputModeGameOnly()); // Los controles vuelven al personaje
		playerController->bShowMouseCursor = false;      
		if (IsValid(musicComponent))
		{
			musicComponent->AdjustVolume(0.2f, musicVolume);
		}

	}
	else 
	{
		if (IsValid (pauseWidgetClass))
		{
			pausePanel = CreateWidget<UPauseWidgetCPP>(playerController, pauseWidgetClass);
			if (IsValid(pausePanel))
			{
				pausePanel->AddToViewport(); 
			}
		}

		pause = true;
		UGameplayStatics::SetGamePaused(GetWorld(), true);      
		playerController->SetInputMode(FInputModeGameAndUI());   // Teclado y botones funcionan a la vez
		playerController->bShowMouseCursor = true; 
		if (IsValid(musicComponent))
		{
			musicComponent->AdjustVolume(0.2f, 0.2f);
		}
	}             
}

// TRONCO //
void AMyCharacterCPP::RecibirEmpuje(AActor* tronco)
{
    troncoEmpuje = tronco;
    alphaEmpuje = 0.0f;

    // Set Alpha = Alpha + 0.2
    alphaEmpuje = alphaEmpuje + 0.2f;

    // Lerp: de mi posicion a mi posicion con -50 en X
    FVector posActual = GetActorLocation();
    FVector posFinal = FVector(posActual.X - 50.0f, posActual.Y, posActual.Z);
    SetActorLocation(FMath::Lerp(posActual, posFinal, alphaEmpuje));

    // Delay 0.02
    GetWorld()->GetTimerManager().SetTimer(timerEmpuje, this, &AMyCharacterCPP::DespuesEmpuje, 0.02f);
}

void AMyCharacterCPP::DespuesEmpuje()
{
    if (alphaEmpuje < 1.0f)
    {
       // se repite (como el Branch True del Blueprint)
       alphaEmpuje = alphaEmpuje + 0.2f;
       FVector posActual = GetActorLocation();
       FVector posFinal = FVector(posActual.X - 50.0f, posActual.Y, posActual.Z);
       SetActorLocation(FMath::Lerp(posActual, posFinal, alphaEmpuje));
       GetWorld()->GetTimerManager().SetTimer(timerEmpuje, this, &AMyCharacterCPP::DespuesEmpuje, 0.02f);
    }
    else
    {
       if (death == false)
       {
          EnableInput(UGameplayStatics::GetPlayerController(this, 0));
       }
       if (IsValid(troncoEmpuje))
       {
          troncoEmpuje->Destroy();
       }
    }
}



