#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "LevelTimerData.generated.h"

/** One row of /Game/DataTables/LevelTimerData: a playable level and its countdown. */
USTRUCT(BlueprintType)
struct FLevelTimerData : public FTableRowBase
{
	GENERATED_BODY()

	/** Order of the level. Landing in level N opens level N + 1. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	int32 LevelID = 0;

	/** Name of the map asset, for example Level01. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	FName LevelName;

	/** Seconds on the clock when the level starts. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	float TimerValue = 30.0f;
};
