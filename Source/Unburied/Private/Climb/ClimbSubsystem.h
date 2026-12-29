#pragma once

#include "Math/RandomStream.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ClimbSubsystem.generated.h"

/**
 * Holds what belongs to the current climb and must survive a change of room.
 *
 * Every gameplay random number must come from GetRandom(), so that a climb can be repeated
 * from its seed. The test Unburied.Foundations.NoOtherRandom enforces this.
 */
UCLASS()
class UClimbSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** The subsystem for the game that this object is in. */
	static UClimbSubsystem& Get(const UObject* WorldContext);

	/** Starts the climb's random stream again from this seed. */
	void StartClimb(int32 Seed);

	/** The climb's one random stream. Keep the reference: a copy would repeat the same numbers. */
	FRandomStream& GetRandom();

	int32 GetSeed() const { return Random.GetInitialSeed(); }

private:
	FRandomStream Random;
	bool bClimbStarted = false;
};
