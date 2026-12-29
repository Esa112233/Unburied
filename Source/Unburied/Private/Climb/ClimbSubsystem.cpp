#include "Climb/ClimbSubsystem.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogClimb, Log, All);

UClimbSubsystem& UClimbSubsystem::Get(const UObject* WorldContext)
{
	check(WorldContext && WorldContext->GetWorld() && WorldContext->GetWorld()->GetGameInstance());
	return *WorldContext->GetWorld()->GetGameInstance()->GetSubsystem<UClimbSubsystem>();
}

void UClimbSubsystem::StartClimb(int32 Seed)
{
	Random.Initialize(Seed);
	bClimbStarted = true;
	UE_LOG(LogClimb, Display, TEXT("Climb started with seed %d"), Seed);
}

FRandomStream& UClimbSubsystem::GetRandom()
{
	ensureMsgf(bClimbStarted, TEXT("A random number was asked for before StartClimb gave the climb a seed."));
	return Random;
}
