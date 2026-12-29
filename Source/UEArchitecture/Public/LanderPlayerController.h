#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LanderPlayerController.generated.h"

class UPauseMenuWidget;

/** Opens and closes the pause menu and switches between mouse and game input. */
UCLASS()
class UEARCHITECTURE_API ALanderPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ALanderPlayerController();

	UFUNCTION(BlueprintCallable, Category = "Lander | Pause")
	void TogglePauseMenu();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, Category = "Lander | Pause")
	TSubclassOf<UPauseMenuWidget> PauseMenuClass;

private:
	UPROPERTY()
	TObjectPtr<UPauseMenuWidget> PauseMenu;
};
