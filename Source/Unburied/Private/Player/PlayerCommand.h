#pragma once

#include "Math/Vector2D.h"

enum class EPlayerAction : uint8
{
	Move,
	Aim,
	Attack,
	Special,
	Cast,
	Drift,
	Interact,
	Count
};

/** One thing the player asks Morrow to do, whether it came from a device, a test or a bot. */
struct FPlayerCommand
{
	EPlayerAction Action = EPlayerAction::Move;

	/** World X and Y. Move and Aim only: it holds until the next command, and zero stops moving. */
	FVector2D Direction = FVector2D::ZeroVector;

	/** Move and Aim are held. Every other action is a single press. */
	bool IsPress() const { return Action != EPlayerAction::Move && Action != EPlayerAction::Aim; }
};
