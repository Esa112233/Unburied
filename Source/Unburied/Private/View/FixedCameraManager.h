#pragma once

#include "Camera/PlayerCameraManager.h"
#include "FixedCameraManager.generated.h"

/**
 * Looks at the player's character from a fixed angle, follows it smoothly and never turns.
 * Also fades the walls that hide it. Only changes what is drawn, never what happens.
 */
UCLASS()
class AFixedCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

protected:
	virtual void UpdateViewTarget(FTViewTarget& OutTarget, float DeltaTime) override;

private:
	void FadeWalls(const FVector& Camera, const APawn& Character, float DeltaTime) const;

	/** What the camera looks at. It trails a little behind the character. */
	FVector Focus = FVector::ZeroVector;
	TWeakObjectPtr<AActor> Followed;
};
