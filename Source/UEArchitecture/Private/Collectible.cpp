#include "Collectible.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "LanderGameMode.h"
#include "Ship.h"

ACollectible::ACollectible()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	SetRootComponent(MeshComponent);
	MeshComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	MeshComponent->SetGenerateOverlapEvents(true);
}

void ACollectible::BeginPlay()
{
	Super::BeginPlay();
	MeshComponent->OnComponentBeginOverlap.AddDynamic(this, &ACollectible::OnOverlapBegin);
}

void ACollectible::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AddActorWorldRotation(FRotator(0.0f, SpinSpeed * DeltaSeconds, 0.0f));
}

void ACollectible::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->IsA(AShip::StaticClass()))
	{
		Collect();
	}
}

void ACollectible::Collect()
{
	ALanderGameMode* GameMode = GetWorld()->GetAuthGameMode<ALanderGameMode>();
	if (bIsCollected || !GameMode || GameMode->IsLevelEnding())
	{
		return;
	}

	bIsCollected = true;
	GameMode->IncreaseTimer(CollectibleValue);
	Destroy();
}
