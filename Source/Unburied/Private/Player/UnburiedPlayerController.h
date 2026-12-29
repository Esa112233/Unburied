#pragma once

#include "GameFramework/PlayerController.h"
#include "Player/PlayerCommand.h"
#include "UnburiedPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/** Turns keyboard, mouse and gamepad input into player commands for the character it controls. */
UCLASS()
class AUnburiedPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AUnburiedPlayerController();

	virtual void PlayerTick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Finds the mouse on the screen, and the line that goes from there into the world. */
	virtual bool FindMouse(FVector2D& OutScreen, FVector& OutOrigin, FVector& OutDirection) const;

private:
	void CreateActions();
	void OnMove(const FInputActionValue& Value);
	void OnStickAim(const FInputActionValue& Value);
	void OnPress(EPlayerAction Action);

	/** Aims at the mouse, unless a gamepad stick has aimed since the mouse last moved. */
	void AimAtMouse();

	/** Turns right and up on the screen into a direction in the world. */
	FVector2D ScreenToWorld(const FVector2D& Screen) const;

	void SendCommand(const FPlayerCommand& Command) const;

	/** One for each EPlayerAction, in the same order. */
	UPROPERTY()
	TArray<TObjectPtr<UInputAction>> Actions;

	UPROPERTY()
	TObjectPtr<UInputMappingContext> DefaultKeys;

	FVector2D LastMouse = FVector2D::ZeroVector;
	bool bAimWithMouse = true;
};
