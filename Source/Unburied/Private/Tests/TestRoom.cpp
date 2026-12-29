#include "Tests/TestRoom.h"

#if WITH_TESTS

#include "Engine/World.h"
#include "View/Wall.h"

void SpawnTestRoom(UWorld& World, const FVector& FloorCentre, double Size, double WallHeight)
{
	constexpr double Thickness = 50.0;
	const double Offset = (Size + Thickness) * 0.5;
	for (const FVector& Side : {FVector::ForwardVector, FVector::BackwardVector, FVector::RightVector, FVector::LeftVector})
	{
		AWall* Wall = World.SpawnActor<AWall>(FloorCentre + Side * Offset + FVector(0.0, 0.0, WallHeight * 0.5), FRotator::ZeroRotator);
		const double Length = Size + Thickness * 2.0;
		Wall->SetSize(Side.X != 0.0 ? FVector(Thickness, Length, WallHeight) : FVector(Length, Thickness, WallHeight));
	}
}

#endif
