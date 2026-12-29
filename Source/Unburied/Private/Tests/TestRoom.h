#pragma once

#include "CoreMinimal.h"

#if WITH_TESTS

class UWorld;

/** Puts four walls on the floor, around a square of this size inside them, in Unreal units. */
void SpawnTestRoom(UWorld& World, const FVector& FloorCentre, double Size, double WallHeight);

#endif
