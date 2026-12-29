#pragma once

#include "Math/Vector2D.h"
#include "UObject/Interface.h"
#include "PlayerCommand.generated.h"

enum class EPlayerAction : uint8
{
	Move,
	Aim,
	Attack,
	Special,
	Cast,
	Drift,
	Interact
};

/** One thing the player asks Morrow to do, whether it came from a device, a test or a bot. */
struct FPlayerCommand
{
	EPlayerAction Action = EPlayerAction::Move;

	/** World X and Y. Move and Aim only: it holds until the next command, and zero stops moving. */
	FVector2D Direction = FVector2D::ZeroVector;
};

UINTERFACE()
class UPlayerCommandReceiver : public UInterface
{
	GENERATED_BODY()
};

/** The only way that player actions reach a character. */
class IPlayerCommandReceiver
{
	GENERATED_BODY()

public:
	virtual void HandleCommand(const FPlayerCommand& Command) = 0;
};
