#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LanderGameMode.generated.h"

class UDataTable;
class UUserWidget;
struct FLevelTimerData;

/** The rules: countdown, winning, restarting and the order of the levels. */
UCLASS()
class UEARCHITECTURE_API ALanderGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ALanderGameMode();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Lander | Timer")
	void IncreaseTimer(float Seconds);

	UFUNCTION(BlueprintCallable, Category = "Lander | Timer")
	void StopTimer();

	UFUNCTION(BlueprintPure, Category = "Lander | Timer")
	float GetTimeRemaining() const { return TimeRemaining; }

	/** Total seconds added by pickups. The HUD watches it to flash "+5". */
	UFUNCTION(BlueprintPure, Category = "Lander | Timer")
	float GetBonusTime() const { return BonusTime; }

	/** LevelID of the open level, or INDEX_NONE when it has no row (menu, prototype). */
	UFUNCTION(BlueprintPure, Category = "Lander | Levels")
	int32 GetCurrentLevelID() const { return CurrentLevelID; }

	/** Opens the level with the next ID, or the main menu after the last one. */
	UFUNCTION(BlueprintCallable, Category = "Lander | Levels")
	void LoadNextLevel();

	/** Shows why the attempt ended and reopens the level after RestartDelay. Runs once per attempt. */
	UFUNCTION(BlueprintCallable, Category = "Lander | Levels")
	void RestartLevel(const FText& Reason);

	/** Called by the goal: stops the clock so nothing can end the attempt any more. */
	void HandleLevelWon();

	/** True once the attempt is won or lost. */
	UFUNCTION(BlueprintPure, Category = "Lander | Levels")
	bool IsLevelEnding() const { return bIsLevelEnding; }

	UFUNCTION(BlueprintPure, Category = "Lander | Levels")
	FText GetStatusMessage() const { return StatusMessage; }

protected:
	virtual void BeginPlay() override;

	const FLevelTimerData* FindLevelByName(FName LevelName) const;
	const FLevelTimerData* FindLevelByID(int32 LevelID) const;
	void ReopenCurrentLevel();

	UPROPERTY(EditDefaultsOnly, Category = "Lander | Levels")
	TObjectPtr<UDataTable> LevelTimerTable;

	UPROPERTY(EditDefaultsOnly, Category = "Lander | Levels")
	FName MainMenuLevelName = TEXT("MainMenu");

	/** Seconds between a failed attempt and the restart, so the player sees what happened. */
	UPROPERTY(EditDefaultsOnly, Category = "Lander | Levels")
	float RestartDelay = 1.2f;

	UPROPERTY(EditDefaultsOnly, Category = "Lander | UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

private:
	FTimerHandle RestartTimer;
	FText StatusMessage;
	float TimeRemaining = 0.0f;
	float BonusTime = 0.0f;
	int32 CurrentLevelID = INDEX_NONE;
	bool bIsTimerRunning = false;
	bool bIsLevelEnding = false;
};
