#include "UI/PauseMenuWidget.h"

#include "Components/Button.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "LanderPlayerController.h"

void UPauseMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetIsFocusable(true);
	ResumeButton->OnClicked.AddUniqueDynamic(this, &UPauseMenuWidget::HandleResume);
	RestartButton->OnClicked.AddUniqueDynamic(this, &UPauseMenuWidget::HandleRestart);
	MainMenuButton->OnClicked.AddUniqueDynamic(this, &UPauseMenuWidget::HandleMainMenu);
	QuitButton->OnClicked.AddUniqueDynamic(this, &UPauseMenuWidget::HandleQuit);
}

FReply UPauseMenuWidget::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	// Hand the focus to the first button, so arrows, Enter and a gamepad work without the mouse.
	return FReply::Handled().SetUserFocus(ResumeButton->TakeWidget(), EFocusCause::SetDirectly);
}

FReply UPauseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (!InKeyEvent.IsRepeat() && (Key == EKeys::Escape || Key == EKeys::P || Key == EKeys::Gamepad_Special_Right))
	{
		HandleResume();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UPauseMenuWidget::HandleResume()
{
	if (ALanderPlayerController* Controller = GetOwningPlayer<ALanderPlayerController>())
	{
		Controller->TogglePauseMenu();
	}
}

void UPauseMenuWidget::HandleRestart()
{
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}

void UPauseMenuWidget::HandleMainMenu()
{
	UGameplayStatics::OpenLevel(this, MainMenuLevelName);
}

void UPauseMenuWidget::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
