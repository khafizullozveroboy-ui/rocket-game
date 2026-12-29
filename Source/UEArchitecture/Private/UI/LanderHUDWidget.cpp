#include "UI/LanderHUDWidget.h"

#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "LanderGameMode.h"
#include "Ship.h"

namespace
{
	void SetShown(UWidget* Widget, bool bShown)
	{
		Widget->SetVisibility(bShown ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	}
}

void ULanderHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetShown(MessageText, false);
	SetShown(BonusText, false);
	SetShown(ControlsText, false);
}

void ULanderHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const ALanderGameMode* GameMode = GetWorld()->GetAuthGameMode<ALanderGameMode>();
	if (!GameMode)
	{
		return;
	}
	const float Now = GetWorld()->GetTimeSeconds();
	const int32 LevelID = GameMode->GetCurrentLevelID();
	const bool bHasLevel = LevelID != INDEX_NONE;

	SetShown(TimeText, bHasLevel);
	SetShown(LevelText, bHasLevel);
	TimeText->SetText(FText::Format(NSLOCTEXT("Lander", "Time", "TIME  {0}"), FText::AsNumber(FMath::CeilToInt(GameMode->GetTimeRemaining()))));
	TimeText->SetColorAndOpacity(GameMode->GetTimeRemaining() > 5.0f ? FLinearColor::White : DangerColor);
	LevelText->SetText(FText::Format(NSLOCTEXT("Lander", "Level", "LEVEL  {0}"), FText::AsNumber(LevelID)));

	if (const AShip* Ship = Cast<AShip>(GetOwningPlayerPawn()))
	{
		const bool bIsSlowEnough = Ship->GetCurrentVelocity() <= Ship->GetMaxLandingVelocity();
		SpeedText->SetText(FText::Format(NSLOCTEXT("Lander", "Speed", "SPEED  {0}"), FText::AsNumber(FMath::RoundToInt(Ship->GetCurrentVelocity()))));
		SpeedText->SetColorAndOpacity(bIsSlowEnough ? SafeColor : DangerColor);
	}

	if (GameMode->GetBonusTime() > ShownBonus)
	{
		BonusText->SetText(FText::Format(NSLOCTEXT("Lander", "Bonus", "+{0}"), FText::AsNumber(FMath::RoundToInt(GameMode->GetBonusTime() - ShownBonus))));
		ShownBonus = GameMode->GetBonusTime();
		BonusHideTime = Now + 1.5f;
	}
	SetShown(BonusText, Now < BonusHideTime);

	SetShown(ControlsText, LevelID == 1 && Now < ControlsDuration);

	SetShown(MessageText, GameMode->IsLevelEnding());
	MessageText->SetText(GameMode->GetStatusMessage());
}
