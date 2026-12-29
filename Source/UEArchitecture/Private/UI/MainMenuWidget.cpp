#include "UI/MainMenuWidget.h"

#include "Components/Button.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	StartButton->OnClicked.AddUniqueDynamic(this, &UMainMenuWidget::HandleStart);
	QuitButton->OnClicked.AddUniqueDynamic(this, &UMainMenuWidget::HandleQuit);

	if (APlayerController* Controller = GetOwningPlayer())
	{
		Controller->SetShowMouseCursor(true);
		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(StartButton->TakeWidget());
		Controller->SetInputMode(InputMode);
	}
}

void UMainMenuWidget::HandleStart()
{
	UGameplayStatics::OpenLevel(this, FirstLevelName);
}

void UMainMenuWidget::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
