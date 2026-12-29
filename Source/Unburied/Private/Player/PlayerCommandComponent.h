#pragma once

#include "Components/ActorComponent.h"
#include "Player/PlayerCommand.h"
#include "PlayerCommandComponent.generated.h"

/**
 * The only way that player actions reach a character. Devices, tests and bots all call
 * SendCommand. A press that comes too early is remembered for a moment and tried again.
 */
UCLASS()
class UPlayerCommandComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Carries out a command. Returns false if the action is not allowed right now. */
	using FHandler = TFunction<bool(const FPlayerCommand&)>;

	UPlayerCommandComponent();

	/** Set by the character that obeys the commands. */
	void SetHandler(FHandler InHandler) { Handler = MoveTemp(InHandler); }

	void SendCommand(const FPlayerCommand& Command);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	FHandler Handler;

	/** The latest press that was not allowed yet. A newer press replaces it. */
	TOptional<FPlayerCommand> EarlyPress;
	double EarlyPressTime = 0.0;
};
