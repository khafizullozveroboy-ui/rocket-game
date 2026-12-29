#include "Mover.h"

#include "Components/SceneComponent.h"
#include "GameFramework/Actor.h"

UMover::UMover()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;
}

void UMover::BeginPlay()
{
	Super::BeginPlay();

	const FTransform OwnerTransform = GetOwner()->GetTransform();
	WorldStartPosition = OwnerTransform.TransformPosition(LocalStartPosition);
	WorldEndPosition = OwnerTransform.TransformPosition(LocalEndPosition);

	// Start equal to end means "this obstacle stands still".
	bCanMove = !WorldStartPosition.Equals(WorldEndPosition, 1.0f) && MovementSpeed > 0.0f;
	SetComponentTickEnabled(bCanMove);

	if (bCanMove && GetOwner()->GetRootComponent())
	{
		GetOwner()->GetRootComponent()->SetMobility(EComponentMobility::Movable);
	}
}

void UMover::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const FVector Target = bMovingToEnd ? WorldEndPosition : WorldStartPosition;
	// Constant speed, and it stops exactly on the target, so it cannot overshoot.
	const FVector NewLocation = FMath::VInterpConstantTo(GetOwner()->GetActorLocation(), Target, DeltaTime, MovementSpeed);
	GetOwner()->SetActorLocation(NewLocation);

	if (NewLocation.Equals(Target, 0.1f))
	{
		bMovingToEnd = !bMovingToEnd;
	}
}
