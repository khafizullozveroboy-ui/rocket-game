#include "Goal.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "LanderGameMode.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Ship.h"
#include "TimerManager.h"

AGoal::AGoal()
{
	PrimaryActorTick.bCanEverTick = false;

	GoalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GoalMesh"));
	SetRootComponent(GoalMesh);
	GoalMesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	GoalMesh->SetNotifyRigidBodyCollision(true);
}

void AGoal::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
	FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

	if (bIsGoalReached || !Other || !Other->IsA(AShip::StaticClass()))
	{
		return;
	}

	AShip* Ship = Cast<AShip>(Other);
	// Bumping into the side of the pad is not a landing, and neither is a crash.
	const bool bIsOnTop = FMath::Abs(HitNormal.Z) > 0.7f && Ship->GetActorLocation().Z > HitLocation.Z;
	if (bIsOnTop && Ship->IsSafeToLand())
	{
		HandleGoalReached(Ship);
	}
}

void AGoal::HandleGoalReached(AShip* Ship)
{
	ALanderGameMode* GameMode = GetWorld()->GetAuthGameMode<ALanderGameMode>();
	if (!GameMode || GameMode->IsLevelEnding())
	{
		return;
	}

	bIsGoalReached = true;
	Ship->SetInputEnabled(false);
	GameMode->HandleLevelWon();
	UE_LOG(LogTemp, Log, TEXT("Goal reached: speed %.0f"), Ship->GetCurrentVelocity());

	if (CelebrationEffect)
	{
		// Auto-destroy is off: otherwise the component can vanish before it tells us that it finished.
		UNiagaraComponent* Effect = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			this, CelebrationEffect, Ship->GetActorLocation(), FRotator::ZeroRotator, FVector::OneVector, false);
		if (Effect)
		{
			Effect->OnSystemFinished.AddDynamic(this, &AGoal::HandleCelebrationFinished);
		}
	}
	GetWorldTimerManager().SetTimer(CelebrationTimer, this, &AGoal::OpenNextLevel, MaxCelebrationTime, false);
}

void AGoal::HandleCelebrationFinished(UNiagaraComponent* FinishedComponent)
{
	OpenNextLevel();
}

void AGoal::OpenNextLevel()
{
	if (bIsNextLevelRequested)
	{
		return;
	}
	bIsNextLevelRequested = true;
	GetWorldTimerManager().ClearTimer(CelebrationTimer);

	if (ALanderGameMode* GameMode = GetWorld()->GetAuthGameMode<ALanderGameMode>())
	{
		GameMode->LoadNextLevel();
	}
}
