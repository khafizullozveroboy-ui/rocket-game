#include "CustomTriggerVolume.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "LanderGameMode.h"
#include "Ship.h"

UCustomTriggerVolume::UCustomTriggerVolume()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCustomTriggerVolume::BeginPlay()
{
	Super::BeginPlay();

	if (UBoxComponent* Box = GetOwner()->FindComponentByClass<UBoxComponent>())
	{
		Box->OnComponentBeginOverlap.AddDynamic(this, &UCustomTriggerVolume::OnOverlapBegin);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has a CustomTriggerVolume but no BoxComponent"), *GetOwner()->GetName());
	}
}

void UCustomTriggerVolume::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AShip* Ship = Cast<AShip>(OtherActor);
	ALanderGameMode* GameMode = GetWorld()->GetAuthGameMode<ALanderGameMode>();
	if (Ship && GameMode)
	{
		Ship->SetInputEnabled(false);
		GameMode->RestartLevel(NSLOCTEXT("Lander", "OutOfBounds", "OUT OF BOUNDS"));
	}
}
