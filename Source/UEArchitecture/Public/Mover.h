#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Mover.generated.h"

/** Moves its owner back and forth between two points given in the owner's local space. */
UCLASS(ClassGroup = (Lander), meta = (BlueprintSpawnableComponent))
class UEARCHITECTURE_API UMover : public UActorComponent
{
	GENERATED_BODY()

public:
	UMover();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** True when touching this obstacle destroys the ship at any speed. */
	bool IsDangerous() const { return bCrashOnTouch && bCanMove; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mover", meta = (MakeEditWidget = true))
	FVector LocalStartPosition = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mover", meta = (MakeEditWidget = true))
	FVector LocalEndPosition = FVector::ZeroVector;

	/** cm/s */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mover")
	float MovementSpeed = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mover")
	bool bMovingToEnd = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mover")
	bool bCrashOnTouch = true;

private:
	FVector WorldStartPosition = FVector::ZeroVector;
	FVector WorldEndPosition = FVector::ZeroVector;
	bool bCanMove = false;
};
