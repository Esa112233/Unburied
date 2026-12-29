#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Camera/PlayerCameraManager.h"
#include "Data/GameDataSubsystem.h"
#include "Tests/TestPlayerController.h"
#include "Tests/TestWorld.h"
#include "View/Wall.h"

namespace
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** Whether this point is inside the picture of a 16 by 9 screen. */
	bool IsOnScreen(const APlayerCameraManager& Camera, const FVector& Point)
	{
		const FVector Local = Camera.GetCameraRotation().UnrotateVector(Point - Camera.GetCameraLocation());
		const double HalfWidth = Local.X * FMath::Tan(FMath::DegreesToRadians(Camera.GetFOVAngle() * 0.5));
		return Local.X > 0.0 && FMath::Abs(Local.Y) < HalfWidth && FMath::Abs(Local.Z) < HalfWidth * 9.0 / 16.0;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FViewOnScreenTest, "Unburied.Foundations.View.MorrowStaysOnScreen", TestFlags)

bool FViewOnScreenTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(1);
	APlayerController& Controller = TestWorld.AddPlayer(ATestPlayerController::StaticClass());
	APawn& Morrow = *Controller.GetPawn();
	TestWorld.Step();
	const APlayerCameraManager& Camera = *Controller.PlayerCameraManager;
	const FRotator Angle = Camera.GetCameraRotation();
	const FPlayerData& Data = UGameDataSubsystem::Get(&Morrow).Player;

	int32 StepsOffScreen = 0;
	int32 StepsTurned = 0;
	const auto Check = [&]
	{
		TestWorld.Step();
		const FVector HalfHeight(0.0, 0.0, Morrow.GetSimpleCollisionHalfHeight());
		StepsOffScreen += !IsOnScreen(Camera, Morrow.GetActorLocation() + HalfHeight) || !IsOnScreen(Camera, Morrow.GetActorLocation() - HalfHeight);
		StepsTurned += !Camera.GetCameraRotation().Equals(Angle);
	};

	// Goes to each corner of a 20 by 20 metre room at walking speed, then jumps the length
	// of a Drift in one step, which is harder for the camera than a real Drift.
	const double Height = Morrow.GetActorLocation().Z;
	for (const FVector2D& Corner : {FVector2D(1000.0, 1000.0), FVector2D(1000.0, -1000.0), FVector2D(-1000.0, -1000.0), FVector2D(-1000.0, 1000.0)})
	{
		const FVector Goal(Corner, Height);
		while (!Morrow.GetActorLocation().Equals(Goal, 1.0))
		{
			Morrow.SetActorLocation(FMath::VInterpConstantTo(Morrow.GetActorLocation(), Goal, 1.0f / FTestWorld::StepsPerSecond, Data.Move.Speed * 100.0f));
			Check();
		}
		Morrow.SetActorLocation(Goal - Goal.GetSafeNormal2D() * Data.Drift.Distance * 100.0);
		Check();
		Morrow.SetActorLocation(Goal);
		Check();
	}
	TestEqual(TEXT("Steps in which part of Morrow was off the screen"), StepsOffScreen, 0);
	TestEqual(TEXT("Steps in which the camera turned"), StepsTurned, 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FViewWallsTest, "Unburied.Foundations.View.WallsFade", TestFlags)

bool FViewWallsTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(1);
	APawn& Morrow = *TestWorld.AddPlayer(ATestPlayerController::StaticClass()).GetPawn();
	const FViewData& Data = UGameDataSubsystem::Get(&Morrow).View;
	const FRotator Turn(0.0, Data.Camera.Turn, 0.0);

	const auto AddWall = [&](double Up) -> AWall&
	{
		AWall& Wall = TestWorld.Spawn<AWall>(Morrow.GetActorLocation() + Turn.RotateVector(FVector(Up, 0.0, 0.0)));
		Wall.SetActorRotation(Turn);
		Wall.SetSize(FVector(30.0, 500.0, 300.0));
		return Wall;
	};
	const AWall& InFront = AddWall(-150.0);
	const AWall& Behind = AddWall(60.0); // Morrow almost touches it.

	TestWorld.Step();
	TestTrue(TEXT("The wall fades smoothly"), InFront.GetOpacity() < 1.0f && InFront.GetOpacity() > Data.WallFade.Opacity);
	TestWorld.Run(1.0);
	TestEqual(TEXT("A wall in front of Morrow is faded"), InFront.GetOpacity(), Data.WallFade.Opacity);
	TestEqual(TEXT("A wall behind Morrow is solid"), Behind.GetOpacity(), 1.0f);

	Morrow.SetActorLocation(Morrow.GetActorLocation() + Turn.RotateVector(FVector(0.0, 1000.0, 0.0)));
	TestWorld.Run(1.0);
	TestEqual(TEXT("The wall is solid again after Morrow leaves"), InFront.GetOpacity(), 1.0f);
	return true;
}

#endif
