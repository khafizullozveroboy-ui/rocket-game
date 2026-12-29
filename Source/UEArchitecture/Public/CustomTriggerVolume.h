#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CustomTriggerVolume.generated.h"

/** Listens to its owner's box and restarts the level when the ship enters it (out of bounds). */
UCLASS(ClassGroup = (Lander), meta = (BlueprintSpawnableComponent))
class UEARCHITECTURE_API UCustomTriggerVolume : public UActorComponent
{
	GENERATED_BODY()

public:
	UCustomTriggerVolume();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
