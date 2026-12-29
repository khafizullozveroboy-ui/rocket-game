#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LanderHUDWidget.generated.h"

class UTextBlock;

/** Logic of WBP_HUD: time, speed, level and messages. Debug text does not exist in Shipping builds. */
UCLASS(Abstract)
class UEARCHITECTURE_API ULanderHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TimeText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SpeedText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	/** Flashes "+5" next to the time. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BonusText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ControlsText;

	UPROPERTY(EditDefaultsOnly, Category = "Lander")
	FLinearColor SafeColor = FLinearColor(0.15f, 1.0f, 0.25f);

	UPROPERTY(EditDefaultsOnly, Category = "Lander")
	FLinearColor DangerColor = FLinearColor(1.0f, 0.12f, 0.08f);

	/** The controls line shows on level 1 for this many seconds. */
	UPROPERTY(EditDefaultsOnly, Category = "Lander")
	float ControlsDuration = 8.0f;

private:
	float ShownBonus = 0.0f;
	float BonusHideTime = 0.0f;
};
