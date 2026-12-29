#include "LanderGameMode.h"

#include "Blueprint/UserWidget.h"
#include "Data/LevelTimerData.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "LanderPlayerController.h"
#include "Ship.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ALanderGameMode::ALanderGameMode()
{
	PrimaryActorTick.bCanEverTick = true;

	// The ship is placed in each level and possesses itself, so nothing is spawned here.
	DefaultPawnClass = nullptr;
	PlayerControllerClass = ALanderPlayerController::StaticClass();

	static ConstructorHelpers::FObjectFinder<UDataTable> TimerTable(TEXT("/Game/DataTables/LevelTimerData"));
	if (TimerTable.Succeeded())
	{
		LevelTimerTable = TimerTable.Object;
	}

	static ConstructorHelpers::FClassFinder<UUserWidget> HUDWidget(TEXT("/Game/UI/WBP_HUD"));
	if (HUDWidget.Succeeded())
	{
		HUDWidgetClass = HUDWidget.Class;
	}
}

void ALanderGameMode::BeginPlay()
{
	Super::BeginPlay();

	// "true" removes the UEDPIE_0_ prefix that the editor adds while playing.
	const FName CurrentLevelName(*UGameplayStatics::GetCurrentLevelName(this, true));
	if (const FLevelTimerData* Level = FindLevelByName(CurrentLevelName))
	{
		CurrentLevelID = Level->LevelID;
		TimeRemaining = Level->TimerValue;
		bIsTimerRunning = true;
	}

	// The menu has no ship, so it gets no HUD either.
	const bool bHasShip = UGameplayStatics::GetActorOfClass(this, AShip::StaticClass()) != nullptr;
	if (bHasShip && HUDWidgetClass)
	{
		if (UUserWidget* HUDWidget = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass))
		{
			HUDWidget->AddToViewport();
		}
	}
}

void ALanderGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bIsTimerRunning)
	{
		return;
	}

	TimeRemaining = FMath::Max(0.0f, TimeRemaining - DeltaSeconds);
	if (TimeRemaining <= 0.0f)
	{
		if (AShip* Ship = Cast<AShip>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			Ship->SetInputEnabled(false);
		}
		RestartLevel(NSLOCTEXT("Lander", "TimeUp", "TIME UP"));
	}
}

void ALanderGameMode::IncreaseTimer(float Seconds)
{
	if (bIsTimerRunning)
	{
		TimeRemaining += Seconds;
		BonusTime += Seconds;
	}
}

void ALanderGameMode::StopTimer()
{
	bIsTimerRunning = false;
}

void ALanderGameMode::HandleLevelWon()
{
	bIsLevelEnding = true;
	StopTimer();
	StatusMessage = NSLOCTEXT("Lander", "Landed", "SAFE LANDING!");
}

void ALanderGameMode::RestartLevel(const FText& Reason)
{
	if (bIsLevelEnding)
	{
		return;
	}
	bIsLevelEnding = true;
	StopTimer();
	StatusMessage = Reason;
	UE_LOG(LogTemp, Log, TEXT("Restarting level: %s"), *Reason.ToString());
	GetWorldTimerManager().SetTimer(RestartTimer, this, &ALanderGameMode::ReopenCurrentLevel, RestartDelay, false);
}

void ALanderGameMode::ReopenCurrentLevel()
{
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}

void ALanderGameMode::LoadNextLevel()
{
	const FLevelTimerData* NextLevel = CurrentLevelID == INDEX_NONE ? nullptr : FindLevelByID(CurrentLevelID + 1);
	const FName NextLevelName = NextLevel ? NextLevel->LevelName : MainMenuLevelName;
	UE_LOG(LogTemp, Log, TEXT("Opening %s"), *NextLevelName.ToString());
	UGameplayStatics::OpenLevel(this, NextLevelName);
}

const FLevelTimerData* ALanderGameMode::FindLevelByName(FName LevelName) const
{
	if (LevelTimerTable)
	{
		for (const TPair<FName, uint8*>& Row : LevelTimerTable->GetRowMap())
		{
			const FLevelTimerData* Data = reinterpret_cast<const FLevelTimerData*>(Row.Value);
			if (Data && Data->LevelName == LevelName)
			{
				return Data;
			}
		}
	}
	return nullptr;
}

const FLevelTimerData* ALanderGameMode::FindLevelByID(int32 LevelID) const
{
	if (LevelTimerTable)
	{
		for (const TPair<FName, uint8*>& Row : LevelTimerTable->GetRowMap())
		{
			const FLevelTimerData* Data = reinterpret_cast<const FLevelTimerData*>(Row.Value);
			if (Data && Data->LevelID == LevelID)
			{
				return Data;
			}
		}
	}
	return nullptr;
}
