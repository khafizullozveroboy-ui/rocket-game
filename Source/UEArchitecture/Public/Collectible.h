#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Collectible.generated.h"

class UStaticMeshComponent;

/** A pickup that adds seconds to the countdown, once. */
UCLASS()
class UEARCHITECTURE_API ACollectible : public AActor
{
	GENERATED_BODY()

public:
	ACollectible();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void Collect();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collectible")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	/** Seconds added to the timer. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	float CollectibleValue = 5.0f;

	/** Degrees per second, so the pickup catches the eye. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	float SpinSpeed = 90.0f;

private:
	bool bIsCollected = false;
};
