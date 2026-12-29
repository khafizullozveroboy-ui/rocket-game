#include "Ship.h"

#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/CollisionProfile.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "LanderGameMode.h"
#include "Mover.h"
#include "NiagaraFunctionLibrary.h"

AShip::AShip()
{
	PrimaryActorTick.bCanEverTick = true;
	// Before physics, so CurrentVelocity still holds the approach speed when NotifyHit arrives.
	PrimaryActorTick.TickGroup = TG_PrePhysics;

	ShipMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
	SetRootComponent(ShipMesh);
	ShipMesh->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	ShipMesh->SetSimulatePhysics(true);
	ShipMesh->SetNotifyRigidBodyCollision(true);
	ShipMesh->SetGenerateOverlapEvents(true);
	ShipMesh->SetAngularDamping(3.0f);
	ShipMesh->BodyInstance.bUseCCD = true;

	ThrusterFlame = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ThrusterFlame"));
	ThrusterFlame->SetupAttachment(ShipMesh);
	ThrusterFlame->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ThrusterFlame->SetCastShadow(false);
	ThrusterFlame->SetHiddenInGame(true);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(ShipMesh);
	CameraBoom->TargetArmLength = 1000.0f;
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw = false;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bDoCollisionTest = false;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

	AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void AShip::BeginPlay()
{
	Super::BeginPlay();

	// Keep the ship on its play plane: it may only move across its view axis and roll around it.
	const FRotator StartYaw(0.0f, GetActorRotation().Yaw, 0.0f);
	ShipMesh->BodyInstance.CustomDOFPlaneNormal = StartYaw.Vector();
	ShipMesh->SetConstraintMode(EDOFMode::CustomPlane);

	// The camera looks along the start direction and never turns with the ship.
	const float BoomPitch = CameraBoom->GetRelativeRotation().Pitch;
	CameraBoom->SetUsingAbsoluteRotation(true);
	// Refresh the cached transform first. Until then the boom still reports the ship's yaw as its own,
	// and SetWorldRotation would skip the change as "already there".
	CameraBoom->UpdateComponentToWorld();
	CameraBoom->SetWorldRotation(FRotator(BoomPitch, StartYaw.Yaw, 0.0f));

	FlameBaseScale = ThrusterFlame->GetRelativeScale3D();

	if (const APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(ShipMappingContext, 0);
		}
	}
}

void AShip::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(PropelUpAction, ETriggerEvent::Triggered, this, &AShip::PropelUp);
		EnhancedInput->BindAction(RotateAction, ETriggerEvent::Triggered, this, &AShip::Rotate);
	}
}

void AShip::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	CurrentVelocity = GetVelocity().Length();
	UpdateThrusterFlame();
}

void AShip::PropelUp(const FInputActionValue& Value)
{
	if (!bIsInputEnabled || !Value.Get<bool>())
	{
		return;
	}

	// An impulse is added once per frame, so scale it by the frame time (reference: 60 FPS).
	const float FrameScale = 60.0f * GetWorld()->GetDeltaSeconds();
	const FVector Nose = GetActorRotation().RotateVector(FVector::UpVector);
	ShipMesh->AddImpulse(Nose * ImpulseStrength * FrameScale, NAME_None, true);
	LastThrustTime = GetWorld()->GetTimeSeconds();
}

void AShip::Rotate(const FInputActionValue& Value)
{
	if (!bIsInputEnabled)
	{
		return;
	}

	// Torque is a force: physics already multiplies it by the step time, so no frame scaling here.
	// The minus makes D (+1) turn the nose clockwise as seen by the camera.
	const FVector Torque = -GetActorForwardVector() * Value.Get<float>() * TorqueStrength;
	ShipMesh->AddTorqueInRadians(Torque, NAME_None, true);
}

void AShip::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
	FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	// A moving obstacle can hit a ship that is hovering still, so the ship's own speed is not enough here.
	const UMover* Mover = Other ? Other->FindComponentByClass<UMover>() : nullptr;
	if (Mover && Mover->IsDangerous())
	{
		Crash();
		return;
	}

	HandleShipLanding();
}

void AShip::HandleShipLanding()
{
	if (!IsSafeToLand())
	{
		Crash();
	}
}

bool AShip::IsLandedSafely() const
{
	return FMath::Abs(GetActorRotation().Roll) <= AcceptableRollRange;
}

bool AShip::IsSafeToLand() const
{
	return !bIsCrashed && IsLandedSafely() && CurrentVelocity <= MaxLandingVelocity;
}

void AShip::Crash()
{
	ALanderGameMode* GameMode = GetWorld()->GetAuthGameMode<ALanderGameMode>();
	if (bIsCrashed || !GameMode || GameMode->IsLevelEnding())
	{
		return;
	}

	bIsCrashed = true;
	SetInputEnabled(false);
	UE_LOG(LogTemp, Log, TEXT("Ship crashed: speed %.0f, roll %.0f"), CurrentVelocity, GetActorRotation().Roll);

	if (CrashEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, CrashEffect, GetActorLocation());
	}
	GameMode->RestartLevel(NSLOCTEXT("Lander", "Crashed", "CRASHED"));
}

void AShip::SetInputEnabled(bool bEnabled)
{
	bIsInputEnabled = bEnabled;
}

void AShip::UpdateThrusterFlame()
{
	const float Now = GetWorld()->GetTimeSeconds();
	const bool bThrusting = bIsInputEnabled && LastThrustTime >= 0.0f && Now - LastThrustTime < 0.08f;
	ThrusterFlame->SetHiddenInGame(!bThrusting);
	if (bThrusting)
	{
		const float Flicker = 1.0f + 0.2f * FMath::Sin(Now * 55.0f);
		ThrusterFlame->SetRelativeScale3D(FlameBaseScale * FVector(1.0f, 1.0f, Flicker));
	}
}
