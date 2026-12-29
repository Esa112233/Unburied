#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Data/GameDataSubsystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputCoreTypes.h"
#include "InputKeyEventArgs.h"
#include "Player/Morrow.h"
#include "Player/PlayerCommandComponent.h"
#include "Tests/TestFlags.h"
#include "Tests/TestPlayerController.h"
#include "Tests/TestRoom.h"
#include "Tests/TestWorld.h"

namespace
{
	/** Morrow on a flat floor, controlled by a player at this computer. */
	struct FMoveFixture
	{
		FTestWorld TestWorld{1};
		APlayerController& Controller;
		AMorrow& Morrow;
		UPlayerCommandComponent& Commands;

		FMoveFixture()
			: Controller(TestWorld.AddPlayer(ATestPlayerController::StaticClass()))
			, Morrow(*CastChecked<AMorrow>(Controller.GetPawn()))
			, Commands(*Morrow.FindComponentByClass<UPlayerCommandComponent>())
		{
			PlaceAt(FVector2D::ZeroVector);
		}

		/** Puts Morrow here, standing still on the floor. */
		void PlaceAt(const FVector2D& Place)
		{
			Commands.SendCommand({EPlayerAction::Move, FVector2D::ZeroVector});
			Morrow.GetCharacterMovement()->StopMovementImmediately();
			Morrow.SetActorLocation(FVector(Place, Morrow.GetSimpleCollisionHalfHeight() + 2.0));
			TestWorld.Run(0.2);
		}

		void Move(double Degrees) { Commands.SendCommand({EPlayerAction::Move, FVector2D(1.0, 0.0).GetRotated(Degrees)}); }
		FVector2D Location() const { return FVector2D(Morrow.GetActorLocation()); }
		double Speed() const { return Morrow.GetVelocity().Size2D(); }
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveSpeedTest, "Unburied.PlayerCombat.Move.OneSecond", TestFlags)

bool FMoveSpeedTest::RunTest(const FString& Parameters)
{
	FMoveFixture Fixture;
	const FPlayerMoveData& Data = UGameDataSubsystem::Get(&Fixture.Morrow).Player.Move;
	for (int32 Degrees = 0; Degrees < 360; Degrees += 45)
	{
		Fixture.PlaceAt(FVector2D::ZeroVector);
		const FVector2D Start = Fixture.Location();
		Fixture.Move(Degrees);
		Fixture.TestWorld.Run(Data.TimeToFullSpeed * 0.5);
		TestTrue(TEXT("Speeds up instead of starting at full speed"), Fixture.Speed() < Data.Speed * 90.0);
		Fixture.TestWorld.Run(Data.TimeToFullSpeed * 0.5);
		TestNearlyEqual(TEXT("Full speed is reached in time"), Fixture.Speed(), Data.Speed * 100.0, 1.0);
		Fixture.TestWorld.Run(1.0 - Data.TimeToFullSpeed);

		const FVector2D Moved = (Fixture.Location() - Start) / 100.0;
		TestTrue(FString::Printf(TEXT("%d degrees: moved %f metres in 1 second, expected 5.5 to 6"), Degrees, Moved.Size()), Moved.Size() >= 5.5 && Moved.Size() <= 6.0);
		TestTrue(TEXT("Moved in the direction that was held"), Moved.GetSafeNormal().Equals(FVector2D(1.0, 0.0).GetRotated(Degrees), 0.001));
	}

	Fixture.Commands.SendCommand({EPlayerAction::Move, FVector2D::ZeroVector});
	Fixture.TestWorld.Run(0.2);
	TestEqual(TEXT("Letting go stops Morrow"), Fixture.Speed(), 0.0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveKeyTest, "Unburied.PlayerCombat.Move.Keyboard", TestFlags)

bool FMoveKeyTest::RunTest(const FString& Parameters)
{
	FMoveFixture Fixture;
	const FVector2D Start = Fixture.Location();
	const auto Send = [&Fixture](EInputEvent Event)
	{
		Fixture.Controller.InputKey(FInputKeyEventArgs(nullptr, FInputDeviceId::CreateFromInternalId(0), EKeys::W, Event, 1.0f, false, 0));
	};
	Send(IE_Pressed);
	Fixture.TestWorld.Step();
	TestTrue(TEXT("Morrow moves in the same step as the key press"), Fixture.Location() != Start);
	Fixture.TestWorld.Run(0.5);

	const FVector2D Up = FVector2D(1.0, 0.0).GetRotated(UGameDataSubsystem::Get(&Fixture.Morrow).View.Camera.Turn);
	TestTrue(TEXT("W moves up on the screen"), (Fixture.Location() - Start).GetSafeNormal().Equals(Up, 0.001));
	Send(IE_Released);
	Fixture.TestWorld.Run(0.2);
	TestEqual(TEXT("Letting go stops Morrow"), Fixture.Speed(), 0.0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveRoomTest, "Unburied.PlayerCombat.Move.CannotLeaveRoom", TestFlags)

bool FMoveRoomTest::RunTest(const FString& Parameters)
{
	// The walls nearest the camera will be less than half a metre high, so low ones must hold too. 40 cm is
	// the lowest that works: it is taller than the round bottom of the capsule.
	constexpr double HalfSize = 700.0;
	for (const double WallHeight : {300.0, 40.0})
	{
		FMoveFixture Fixture;
		SpawnTestRoom(Fixture.TestWorld.GetWorld(), FVector::ZeroVector, HalfSize * 2.0, WallHeight);
		const double Limit = HalfSize - Fixture.Morrow.GetSimpleCollisionRadius();
		const double Height = Fixture.Morrow.GetSimpleCollisionHalfHeight();

		// From inside each corner, and from far enough away to hit it at full speed.
		double Farthest = 0.0;
		double Highest = 0.0;
		for (const double FromWall : {1.0, 200.0})
		{
			for (const FVector2D& Corner : {FVector2D(1.0, 1.0), FVector2D(1.0, -1.0), FVector2D(-1.0, -1.0), FVector2D(-1.0, 1.0)})
			{
				for (int32 Degrees = 0; Degrees < 360; Degrees += 15)
				{
					Fixture.PlaceAt(Corner * (Limit - FromWall));
					Fixture.Move(Degrees);
					for (int32 Step = 0; Step < FTestWorld::StepsPerSecond; ++Step)
					{
						Fixture.TestWorld.Step();
						Farthest = FMath::Max(Farthest, Fixture.Location().GetAbsMax());
						Highest = FMath::Max(Highest, FMath::Abs(Fixture.Morrow.GetActorLocation().Z - Height));
					}
				}
			}
		}
		TestTrue(FString::Printf(TEXT("%.0f cm walls: Morrow got %f from the middle, the limit is %f"), WallHeight, Farthest, Limit), Farthest <= Limit + 0.1);
		TestTrue(FString::Printf(TEXT("%.0f cm walls: Morrow reached the walls"), WallHeight), Farthest > Limit - 1.0);
		TestTrue(FString::Printf(TEXT("%.0f cm walls: Morrow left the floor by %f"), WallHeight, Highest), Highest < 3.0); // Unreal lets characters float up to 2.4 cm.
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveSlideTest, "Unburied.PlayerCombat.Move.SlidesAlongWalls", TestFlags)

bool FMoveSlideTest::RunTest(const FString& Parameters)
{
	constexpr double HalfSize = 700.0;
	FMoveFixture Fixture;
	SpawnTestRoom(Fixture.TestWorld.GetWorld(), FVector::ZeroVector, HalfSize * 2.0, 300.0);
	const double Limit = HalfSize - Fixture.Morrow.GetSimpleCollisionRadius();
	const double FullSpeed = UGameDataSubsystem::Get(&Fixture.Morrow).Player.Move.Speed * 100.0;

	// Into each of the four walls, leaning to either side.
	for (int32 Wall = 0; Wall < 360; Wall += 90)
	{
		for (const double Lean : {-45.0, 45.0})
		{
			Fixture.PlaceAt(FVector2D(Limit - 1.0, 0.0).GetRotated(Wall));
			Fixture.Move(Wall + Lean);
			Fixture.TestWorld.Run(1.0);

			// As if the wall were always straight ahead, along X.
			const FVector2D Local = Fixture.Location().GetRotated(-Wall);
			const double Share = FullSpeed * FMath::Sin(FMath::DegreesToRadians(45.0)); // The part of the speed that is along the wall.
			const FString What = FString::Printf(TEXT("Wall at %d, leaning %.0f: "), Wall, Lean);
			TestTrue(What + TEXT("slides to the side that Morrow leans"), Local.Y * Lean > 0.0);
			TestTrue(What + FString::Printf(TEXT("slid %f, expected %f to %f"), FMath::Abs(Local.Y), Share * 0.9, FullSpeed), FMath::IsWithin(FMath::Abs(Local.Y), Share * 0.9, FullSpeed));
			TestTrue(What + TEXT("stays at the wall"), Local.X <= Limit + 0.1 && Local.X > Limit - 2.0);
		}

		Fixture.PlaceAt(FVector2D(Limit - 100.0, 0.0).GetRotated(Wall));
		Fixture.Move(Wall);
		Fixture.TestWorld.Run(1.0);
		TestNearlyEqual(TEXT("Walking straight into a wall stops"), Fixture.Speed(), 0.0, 1.0);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMoveFacingTest, "Unburied.PlayerCombat.Move.Facing", TestFlags)

bool FMoveFacingTest::RunTest(const FString& Parameters)
{
	FMoveFixture Fixture;
	const auto Check = [this, &Fixture](const TCHAR* What, double Degrees)
	{
		Fixture.TestWorld.Step();
		const double Difference = FMath::FindDeltaAngleDegrees(Fixture.Morrow.GetActorRotation().Yaw, Degrees);
		TestNearlyEqual(FString::Printf(TEXT("%s: degrees away from the right direction"), What), Difference, 0.0, 0.1);
	};

	Fixture.Morrow.SetAttacking(true);
	Fixture.Move(30.0);
	Check(TEXT("Attacking before ever aiming"), 30.0);
	Fixture.Morrow.SetAttacking(false);

	Fixture.Commands.SendCommand({EPlayerAction::Aim, FVector2D(1.0, 0.0).GetRotated(-120.0)});
	Fixture.Move(90.0);
	Check(TEXT("Moving"), 90.0);
	Fixture.Morrow.SetAttacking(true);
	Check(TEXT("Attacking while moving"), -120.0);
	Fixture.Morrow.SetAttacking(false);
	Check(TEXT("After the attack"), 90.0);

	Fixture.Commands.SendCommand({EPlayerAction::Move, FVector2D::ZeroVector});
	Check(TEXT("Standing still keeps the last direction"), 90.0);
	Fixture.Morrow.SetAttacking(true);
	Check(TEXT("Attacking while standing still"), -120.0);
	return true;
}

#endif
