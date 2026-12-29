#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Ship.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UNiagaraSystem;
class USpringArmComponent;
class UStaticMeshComponent;
struct FInputActionValue;

/**
 * The player's rocket. A physics body that is pushed along its nose (PropelUp) and turned (Rotate).
 * It flies in the plane it faces across: the camera looks along the ship's starting forward axis.
 */
UCLASS()
class UEARCHITECTURE_API AShip : public APawn
{
	GENERATED_BODY()

public:
	AShip();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;

	/** True when the ship is upright enough to count as standing. */
	UFUNCTION(BlueprintPure, Category = "Ship | Landing")
	bool IsLandedSafely() const;

	/** Upright and slow enough: the one rule used by the ship, the goal and the HUD. */
	UFUNCTION(BlueprintPure, Category = "Ship | Landing")
	bool IsSafeToLand() const;

	/** Speed in cm/s, measured before the current physics step. */
	UFUNCTION(BlueprintPure, Category = "Ship | Landing")
	float GetCurrentVelocity() const { return CurrentVelocity; }

	UFUNCTION(BlueprintPure, Category = "Ship | Landing")
	float GetMaxLandingVelocity() const { return MaxLandingVelocity; }

	UFUNCTION(BlueprintPure, Category = "Ship | Landing")
	bool IsCrashed() const { return bIsCrashed; }

	/** Ends the attempt once: input off, effect, then the game mode restarts the level. */
	UFUNCTION(BlueprintCallable, Category = "Ship | Landing")
	void Crash();

	UFUNCTION(BlueprintCallable, Category = "Ship | Input")
	void SetInputEnabled(bool bEnabled);

protected:
	virtual void BeginPlay() override;

	void PropelUp(const FInputActionValue& Value);
	void Rotate(const FInputActionValue& Value);
	void HandleShipLanding();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship | Components")
	TObjectPtr<UStaticMeshComponent> ShipMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship | Components")
	TObjectPtr<UStaticMeshComponent> ThrusterFlame;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship | Components")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ship | Components")
	TObjectPtr<UCameraComponent> ViewCamera;

	/** Speed added per 1/60 s of thrust, so the feel does not depend on the frame rate. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship | Movement")
	float ImpulseStrength = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship | Movement")
	float TorqueStrength = 10.0f;

	/** Touching anything faster than this (cm/s) is a crash. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship | Movement")
	float MaxLandingVelocity = 1000.0f;

	/** Leaning further than this many degrees on contact is a crash. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ship | Movement")
	float AcceptableRollRange = 80.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ship | Input")
	TObjectPtr<UInputMappingContext> ShipMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ship | Input")
	TObjectPtr<UInputAction> PropelUpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ship | Input")
	TObjectPtr<UInputAction> RotateAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ship | Effects")
	TObjectPtr<UNiagaraSystem> CrashEffect;

private:
	void UpdateThrusterFlame();

	float CurrentVelocity = 0.0f;
	float LastThrustTime = -1.0f;
	FVector FlameBaseScale = FVector::OneVector;
	bool bIsInputEnabled = true;
	bool bIsCrashed = false;
};
