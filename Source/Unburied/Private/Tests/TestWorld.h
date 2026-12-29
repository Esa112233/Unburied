#pragma once

#include "CoreMinimal.h"

#if WITH_TESTS

#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Player/PlayerCommandComponent.h"
#include "UObject/StrongObjectPtr.h"

/** A player command and when to send it, in seconds from the start of the run. */
struct FScriptedCommand
{
	double Time = 0.0;
	FPlayerCommand Command;
};

/**
 * An empty world with a flat floor at height 0, for tests. It has its own game instance and
 * climb, and time only moves when the test says so, always in steps of 1/60 second.
 */
class FTestWorld
{
public:
	static constexpr int32 StepsPerSecond = 60;

	explicit FTestWorld(int32 Seed);
	~FTestWorld();
	UE_NONCOPYABLE(FTestWorld);

	UWorld& GetWorld() const { return *World; }

	/** Spawns an actor and stops the test if that fails. */
	template <typename T>
	T& Spawn(const FVector& Location)
	{
		FActorSpawnParameters Parameters;
		Parameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		T* Actor = World->SpawnActor<T>(Location, FRotator::ZeroRotator, Parameters);
		check(Actor);
		return *Actor;
	}

	/** Picks a point from the climb's random stream, within HalfSize of the centre on X and Y. */
	FVector RandomPoint(double HalfSize, double Height) const;

	/** Adds a player, as if someone sat down at this computer. They get this character, or Morrow if there is none. */
	APlayerController& AddPlayer(TSubclassOf<APlayerController> ControllerClass, APawn* Character = nullptr);

	/** Moves time forward by one step. */
	void Step();

	/** Moves time forward, sending each command to the receiver just before the step it falls on. */
	void Run(double Seconds, TConstArrayView<FScriptedCommand> Script = {}, UPlayerCommandComponent* Receiver = nullptr);

private:
	TStrongObjectPtr<UGameInstance> GameInstance;
	TStrongObjectPtr<UWorld> World;
};

#endif
