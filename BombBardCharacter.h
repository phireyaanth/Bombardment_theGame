// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Data/ItemDataStructs.h"
#include "Blueprint/UserWidget.h" 
#include "BombBardCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UBombBardPlayerHUD;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class ABombBardCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ThrowAction;   // new

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Balls;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxBalls = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	int32 Kills = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	int32 MaxKills = 8;


	// HUD class to spawn (set this in the editor to your WBP subclass)
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UBombBardPlayerHUD> PlayerHUDClass;

	// keep it alive
	UPROPERTY()
	UBombBardPlayerHUD* PlayerHUD = nullptr;

	virtual void BeginPlay() override;

	
public:
	ABombBardCharacter();

protected:

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	


protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> WinScreenClass;

	UPROPERTY()
	UUserWidget* WinScreen = nullptr;
	

public:

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowWinScreen();

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

	//getter for health//
	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetHealth() const { return Health; }

	// Quickly refresh the HUD after stat changes
	void UpdateHUD(bool bRefreshTargets = false);


	// --- Balls ---
	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetBalls() const { return Balls; }

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddBalls(float Amount);

	// --- Health ---
	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetHealth(float NewHealth);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ApplyDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void Heal(float Amount);

	//kills
	UFUNCTION(BlueprintCallable, Category = "Stats")
	int32 GetKills() const { return Kills; }

	UFUNCTION(BlueprintCallable, Category = "Stats")
	int32 GetMaxKills() const { return MaxKills; }

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddKill(int32 Amount = 1);

	// Throwing
	UPROPERTY(EditAnywhere, Category = "Throw")
	TSubclassOf<class ABallProjectile> BallProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Throw")
	float ThrowSpeed = 2200.f;

	UFUNCTION(BlueprintCallable, Category = "Throw")
	void ThrowBall();


};

