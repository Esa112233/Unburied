#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Climb/ClimbSubsystem.h"
#include "HAL/FileManager.h"
#include "Internationalization/Regex.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Player/UnburiedPlayerController.h"
#include "Tests/TestFighter.h"
#include "Tests/TestWorld.h"
#include "TimerManager.h"
#include "View/Wall.h"

namespace
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	struct FFightResult
	{
		TArray<FVector> SpawnPositions;
		TArray<FTestDamageEvent> Events;
		TArray<float> FinalHealth;
		TArray<FVector> FinalPositions;
		bool bWallFaded = false;
	};

	enum class EFightCamera
	{
		NoPlayer,
		On,
		Off
	};

	/** Morrow's stand-in follows a script for 10 seconds while two enemies chase and hit it. */
	FFightResult RunScriptedFight(int32 Seed, EFightCamera Camera = EFightCamera::NoPlayer)
	{
		FFightResult Result;
		FTestWorld TestWorld(Seed);

		TArray<ATestFighter*> Fighters;
		for (const TCHAR* Label : {TEXT("Morrow"), TEXT("Enemy1"), TEXT("Enemy2")})
		{
			ATestFighter& Fighter = TestWorld.Spawn<ATestFighter>(TestWorld.RandomPoint(500.0, 100.0));
			Fighter.Label = Label;
			Fighter.Log = &Result.Events;
			Fighters.Add(&Fighter);
			Result.SpawnPositions.Add(Fighter.GetActorLocation());
		}
		Fighters[0]->Target = Fighters[1];
		for (int32 Index = 1; Index < Fighters.Num(); ++Index)
		{
			Fighters[Index]->Target = Fighters[0];
			Fighters[Index]->bAutomatic = true;
		}

		// Half a ring of walls on the camera's side, so that it has something to fade.
		TArray<AWall*> Walls;
		if (Camera != EFightCamera::NoPlayer)
		{
			for (const FVector& Place : {FVector(-1500.0, 0.0, 200.0), FVector(0.0, -1500.0, 200.0)})
			{
				Walls.Add(&TestWorld.Spawn<AWall>(Place));
				Walls.Last()->SetSize(Place.X != 0.0 ? FVector(50.0, 3000.0, 3000.0) : FVector(3000.0, 50.0, 3000.0));
			}
			APlayerController& Controller = TestWorld.AddPlayer(AUnburiedPlayerController::StaticClass(), Fighters[0]);
			if (Camera == EFightCamera::Off)
			{
				Controller.PlayerCameraManager->Destroy();
				Controller.PlayerCameraManager = nullptr;
			}
		}

		TArray<FScriptedCommand> Script = {
			{0.0, {EPlayerAction::Move, FVector2D(1.0, 0.0)}},
			{1.0, {EPlayerAction::Drift}},
			{1.5, {EPlayerAction::Move, FVector2D(0.0, -1.0)}},
			{3.0, {EPlayerAction::Move, FVector2D::ZeroVector}},
			{7.0, {EPlayerAction::Move, FVector2D(-1.0, 1.0)}},
			{7.5, {EPlayerAction::Drift}},
			{8.0, {EPlayerAction::Move, FVector2D::ZeroVector}}};
		for (double Time = 3.5; Time < 10.0; Time += 0.5)
		{
			Script.Add({Time, {EPlayerAction::Attack}});
		}
		TestWorld.Run(10.0, Script, Fighters[0]->Commands);

		for (const ATestFighter* Fighter : Fighters)
		{
			Result.FinalHealth.Add(Fighter->Health);
			Result.FinalPositions.Add(Fighter->GetActorLocation());
		}
		for (const AWall* Wall : Walls)
		{
			Result.bWallFaded |= Wall->GetOpacity() < 1.0f;
		}
		return Result;
	}

	/** The first use of an unseeded random function in this code, or an empty string. */
	FString FindUnseededRandom(const FString& Code)
	{
		// Covers Rand, Rand32, FRand, SRand, RandRange, FRandRange, RandBool, VRand, VRandCone and so on.
		FRegexMatcher Matcher(FRegexPattern(TEXT("\\b(FMath|FPlatformMath|FGenericPlatformMath)\\s*::\\s*\\w*Rand\\w*|\\bs?rand\\s*\\(")), Code);
		return Matcher.FindNext() ? Matcher.GetCaptureGroup(0) : FString();
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTestWorldTimeTest, "Unburied.Foundations.TestWorldTime", TestFlags)

bool FTestWorldTimeTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(1);
	int32 TimerCount = 0;
	FTimerHandle Timer;
	TestWorld.GetWorld().GetTimerManager().SetTimer(Timer, FTimerDelegate::CreateLambda([&TimerCount] { ++TimerCount; }), 0.25f, true);

	const double Start = TestWorld.GetWorld().GetTimeSeconds();
	TestWorld.Step();
	TestNearlyEqual(TEXT("One step is 1/60 second"), TestWorld.GetWorld().GetTimeSeconds() - Start, 1.0 / 60.0, 1e-6);

	TestWorld.Run(2.1);
	TestNearlyEqual(TEXT("Running adds the asked time"), TestWorld.GetWorld().GetTimeSeconds() - Start, 2.1 + 1.0 / 60.0, 1e-4);
	TestEqual(TEXT("Timers fire while time moves"), TimerCount, 8);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRepeatableFightTest, "Unburied.Foundations.SameSeedSameFight", TestFlags)

bool FRepeatableFightTest::RunTest(const FString& Parameters)
{
	const FFightResult First = RunScriptedFight(1234);
	const FFightResult Second = RunScriptedFight(1234);

	// Without these, two fights in which nothing happened would also count as the same.
	const auto Hit = [&First](const TCHAR* Attacker)
	{
		return First.Events.ContainsByPredicate([Attacker](const FTestDamageEvent& Event) { return Event.Attacker == Attacker; });
	};
	TestTrue(TEXT("The script made Morrow hit an enemy"), Hit(TEXT("Morrow")));
	TestTrue(TEXT("An enemy hit Morrow"), Hit(TEXT("Enemy1")) || Hit(TEXT("Enemy2")));
	TestNotEqual(TEXT("Morrow moved"), First.FinalPositions[0], First.SpawnPositions[0]);

	TestTrue(TEXT("Same damage events"), First.Events == Second.Events);
	TestTrue(TEXT("Same final health"), First.FinalHealth == Second.FinalHealth);
	TestTrue(TEXT("Same final positions"), First.FinalPositions == Second.FinalPositions);
	AddInfo(FString::Printf(TEXT("%d damage events, Morrow ended with %f health"), First.Events.Num(), First.FinalHealth[0]));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDifferentSeedTest, "Unburied.Foundations.DifferentSeedDifferentSpawns", TestFlags)

bool FDifferentSeedTest::RunTest(const FString& Parameters)
{
	const FFightResult First = RunScriptedFight(1);
	const FFightResult Second = RunScriptedFight(2);
	for (int32 Index = 0; Index < First.SpawnPositions.Num(); ++Index)
	{
		TestNotEqual(FString::Printf(TEXT("Spawn position %d"), Index), First.SpawnPositions[Index], Second.SpawnPositions[Index]);
	}
	TestFalse(TEXT("Different fights have the same damage events"), First.Events == Second.Events);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCameraFightTest, "Unburied.Foundations.View.CameraDoesNotChangeFight", TestFlags)

bool FCameraFightTest::RunTest(const FString& Parameters)
{
	const FFightResult On = RunScriptedFight(1234, EFightCamera::On);
	const FFightResult Off = RunScriptedFight(1234, EFightCamera::Off);

	TestTrue(TEXT("The camera ran and faded a wall"), On.bWallFaded);
	TestFalse(TEXT("The camera ran when it was off"), Off.bWallFaded);
	TestTrue(TEXT("There was a fight"), !On.Events.IsEmpty());
	TestTrue(TEXT("Same damage events"), On.Events == Off.Events);
	TestTrue(TEXT("Same final health"), On.FinalHealth == Off.FinalHealth);
	TestTrue(TEXT("Same final positions"), On.FinalPositions == Off.FinalPositions);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FNoOtherRandomTest, "Unburied.Foundations.NoOtherRandom", TestFlags)

bool FNoOtherRandomTest::RunTest(const FString& Parameters)
{
	for (const TCHAR* Bad : {TEXT("x = FMath::Rand();"), TEXT("FMath::FRand()"), TEXT("FMath::RandRange(1, 6)"), TEXT("rand()")})
	{
		TestFalse(FString::Printf(TEXT("The search finds %s"), Bad), FindUnseededRandom(Bad).IsEmpty());
	}
	TestTrue(TEXT("The search allows the climb's stream"), FindUnseededRandom(TEXT("Climb.GetRandom().FRandRange(0, 1)")).IsEmpty());

	TArray<FString> Files;
	for (const TCHAR* Pattern : {TEXT("*.h"), TEXT("*.cpp"), TEXT("*.inl")})
	{
		IFileManager::Get().FindFilesRecursive(Files, *FPaths::GameSourceDir(), Pattern, true, false, false);
	}
	Files.RemoveAll([](const FString& File) { return File.Contains(TEXT("/Tests/")); });
	TestTrue(TEXT("Gameplay code was found"), Files.ContainsByPredicate([](const FString& File) { return File.EndsWith(TEXT("ClimbSubsystem.cpp")); }));

	for (const FString& File : Files)
	{
		FString Code;
		if (TestTrue(FString::Printf(TEXT("Can read %s"), *File), FFileHelper::LoadFileToString(Code, *File)))
		{
			const FString Found = FindUnseededRandom(Code);
			TestTrue(FString::Printf(TEXT("%s uses the climb's random stream, not %s"), *File, *Found), Found.IsEmpty());
		}
	}
	return true;
}

#endif
