#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Goal.generated.h"

class AShip;
class UNiagaraComponent;
class UNiagaraSystem;
class UStaticMeshComponent;

/** The landing pad. A safe landing on top of it wins the level. */
UCLASS()
class UEARCHITECTURE_API AGoal : public AActor
{
	GENERATED_BODY()

public:
	AGoal();

	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;

	UFUNCTION(BlueprintPure, Category = "Goal")
	bool IsGoalReached() const { return bIsGoalReached; }

protected:
	void HandleGoalReached(AShip* Ship);

	UFUNCTION()
	void HandleCelebrationFinished(UNiagaraComponent* FinishedComponent);

	void OpenNextLevel();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Goal")
	TObjectPtr<UStaticMeshComponent> GoalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Goal")
	TObjectPtr<UNiagaraSystem> CelebrationEffect;

	/** The next level opens after this many seconds even if the effect never reports that it ended. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Goal")
	float MaxCelebrationTime = 4.0f;

private:
	FTimerHandle CelebrationTimer;
	bool bIsGoalReached = false;
	bool bIsNextLevelRequested = false;
};
