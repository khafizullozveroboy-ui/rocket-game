#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuWidget.generated.h"

class UButton;

/** Logic of WBP_MainMenu. The layout lives in the widget Blueprint; the names must match. */
UCLASS(Abstract)
class UEARCHITECTURE_API UMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void HandleStart();

	UFUNCTION()
	void HandleQuit();

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> StartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> QuitButton;

	UPROPERTY(EditDefaultsOnly, Category = "Lander")
	FName FirstLevelName = TEXT("Level01");
};
