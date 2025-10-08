// Copyright Epic Games, Inc. All Rights Reserved.

#include "BombBardCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BombBard.h"
#include "BallProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "BombBardPlayerHUD.h"   
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"


ABombBardCharacter::ABombBardCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
	
	//set health
	Health = 100.0f;

	//set balls
	Balls = 0;

}

void ABombBardCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ABombBardCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ABombBardCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABombBardCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABombBardCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ABombBardCharacter::LookInput);

		EnhancedInputComponent->BindAction(ThrowAction, ETriggerEvent::Started, this, &ABombBardCharacter::ThrowBall);

	}
	else
	{
		UE_LOG(LogBombBard, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void ABombBardCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void ABombBardCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void ABombBardCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ABombBardCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void ABombBardCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void ABombBardCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void ABombBardCharacter::BeginPlay()
{
	Super::BeginPlay();

	GEngine->AddOnScreenDebugMessage(
		-1,                    // Key (-1 = add new message)
		5.0f,                  // Time (seconds)
		FColor::Green,         // Color
		FString::Printf(TEXT("MaxHealth: %f, Balls: %f"), Health, Balls)  // Message text
	);

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PlayerHUDClass)
		{
			PlayerHUD = CreateWidget<UBombBardPlayerHUD>(PC, PlayerHUDClass);
			if (PlayerHUD)
			{
				PlayerHUD->AddToViewport();
				UpdateHUD(/*bRefreshTargets=*/true);

			}
		}
	}
}

void ABombBardCharacter::UpdateHUD(bool bRefreshTargets /*=false*/)
{
	if (!PlayerHUD) return;

	PlayerHUD->SetHealth(Health, MaxHealth);
	PlayerHUD->SetBall(Balls, MaxBalls);

	if (bRefreshTargets)
	{
		PlayerHUD->SetKills(Kills, MaxKills); // this draws "Targets Left"
	}
}


void ABombBardCharacter::AddBalls(float Amount)
{
	Balls = FMath::Clamp(Balls + Amount, 0.f, MaxBalls);
	UpdateHUD();
}

void ABombBardCharacter::SetHealth(float NewHealth)
{
	Health = FMath::Clamp(NewHealth, 0.f, MaxHealth);
	UpdateHUD();
}

void ABombBardCharacter::ApplyDamage(float Amount)
{
	SetHealth(Health - Amount);
}

void ABombBardCharacter::Heal(float Amount)
{
	SetHealth(Health + Amount);
}


void ABombBardCharacter::ThrowBall()
{
	if (Balls < 1.f || !BallProjectileClass || !FirstPersonCameraComponent) return;

	// Spawn in front of camera so it doesn't collide with you
	const FRotator CamRot = FirstPersonCameraComponent->GetComponentRotation();
	const FVector  CamLoc = FirstPersonCameraComponent->GetComponentLocation();
	const FVector  SpawnLoc = CamLoc + CamRot.Vector() * 100.f;

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.Instigator = this;
	Params.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	if (ABallProjectile* P = GetWorld()->SpawnActor<ABallProjectile>(BallProjectileClass, SpawnLoc, CamRot, Params))
	{
		if (UProjectileMovementComponent* Move = P->FindComponentByClass<UProjectileMovementComponent>())
		{
			Move->Velocity = CamRot.Vector() * ThrowSpeed;
		}

		AddBalls(-1.f);      // you already wrote this; updates HUD too
	}
}

void ABombBardCharacter::AddKill(int32 Amount)
{
	Kills = FMath::Clamp(Kills + Amount, 0, MaxKills);
	UpdateHUD(/*bRefreshTargets=*/true);

	if (PlayerHUD)
	{
		PlayerHUD->SetKills(Kills, MaxKills);   // <-- use this
	}
	if (Kills >= MaxKills)
	{
		ShowWinScreen();
	}
}

void ABombBardCharacter::ShowWinScreen()
{
	if (WinScreen || !WinScreenClass) return;

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		WinScreen = CreateWidget<UUserWidget>(PC, WinScreenClass);
		if (WinScreen)
		{
			WinScreen->AddToViewport(100);                  // on top
			UGameplayStatics::SetGamePaused(GetWorld(), true);

			PC->bShowMouseCursor = true;
			FInputModeUIOnly Mode;
			Mode.SetWidgetToFocus(WinScreen->TakeWidget());
			PC->SetInputMode(Mode);
		}
	}
}



