#include "LanderPlayerController.h"

#include "Components/InputComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Ship.h"
#include "UI/PauseMenuWidget.h"
#include "UObject/ConstructorHelpers.h"

ALanderPlayerController::ALanderPlayerController()
{
	static ConstructorHelpers::FClassFinder<UPauseMenuWidget> PauseWidget(TEXT("/Game/UI/WBP_PauseMenu"));
	if (PauseWidget.Succeeded())
	{
		PauseMenuClass = PauseWidget.Class;
	}
}

void ALanderPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Levels with a ship are played with the keyboard. The menu widget turns the cursor on for itself.
	if (UGameplayStatics::GetActorOfClass(this, AShip::StaticClass()))
	{
		SetShowMouseCursor(false);
		SetInputMode(FInputModeGameOnly());
	}
}

void ALanderPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// P does the same as Esc, because Esc stops Play in the editor.
	InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &ALanderPlayerController::TogglePauseMenu);
	InputComponent->BindKey(EKeys::P, IE_Pressed, this, &ALanderPlayerController::TogglePauseMenu);
	InputComponent->BindKey(EKeys::Gamepad_Special_Right, IE_Pressed, this, &ALanderPlayerController::TogglePauseMenu);
}

void ALanderPlayerController::TogglePauseMenu()
{
	if (PauseMenu)
	{
		PauseMenu->RemoveFromParent();
		PauseMenu = nullptr;
		SetPause(false);
		SetShowMouseCursor(false);
		SetInputMode(FInputModeGameOnly());
		return;
	}

	if (!PauseMenuClass || !Cast<AShip>(GetPawn()))
	{
		return;
	}

	PauseMenu = CreateWidget<UPauseMenuWidget>(this, PauseMenuClass);
	PauseMenu->AddToViewport(10);
	SetPause(true);
	SetShowMouseCursor(true);

	// While paused the menu has the keyboard, so Esc is handled by the widget and closes it again.
	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(PauseMenu->TakeWidget());
	SetInputMode(InputMode);
}
