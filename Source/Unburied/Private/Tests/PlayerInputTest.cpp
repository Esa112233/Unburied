#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "InputCoreTypes.h"
#include "InputKeyEventArgs.h"
#include "Tests/TestFighter.h"
#include "Tests/TestPlayerController.h"
#include "Tests/TestWorld.h"

namespace
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** A character that writes down the commands it gets, controlled by a player at this computer. */
	struct FInputFixture
	{
		FTestWorld TestWorld{1};
		ATestPlayerController& Controller;
		ATestFighter& Character;
		TArray<FPlayerCommand> Received;

		FInputFixture()
			: Controller(*CastChecked<ATestPlayerController>(&TestWorld.AddPlayer(ATestPlayerController::StaticClass())))
			, Character(TestWorld.Spawn<ATestFighter>(FVector(0.0, 0.0, 100.0)))
		{
			Character.Commands->SetHandler([this](const FPlayerCommand& Command) { Received.Add(Command); return true; });
			if (APawn* Usual = Controller.GetPawn())
			{
				Usual->Destroy(); // It starts in the same place, and would push the character.
			}
			Controller.Possess(&Character);
			TestWorld.Step();
			Received.Reset();
		}

		/** Sends a key the same way that the game window does, then moves time by one step. */
		void Send(const FKey& Key, EInputEvent Event, float Amount = 1.0f)
		{
			Controller.InputKey(FInputKeyEventArgs(nullptr, FInputDeviceId::CreateFromInternalId(0), Key, Event, Amount, false, 0));
			TestWorld.Step();
		}

		int32 Count(EPlayerAction Action) const
		{
			return Received.FilterByPredicate([Action](const FPlayerCommand& Command) { return Command.Action == Action; }).Num();
		}

		/** The direction of the last command of this kind, or a value that matches nothing. */
		FVector2D Last(EPlayerAction Action) const
		{
			const int32 Index = Received.FindLastByPredicate([Action](const FPlayerCommand& Command) { return Command.Action == Action; });
			return Index == INDEX_NONE ? FVector2D(-99.0, -99.0) : Received[Index].Direction;
		}
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInputPressTest, "Unburied.Foundations.Input.EveryButton", TestFlags)

bool FInputPressTest::RunTest(const FString& Parameters)
{
	const TPair<EPlayerAction, FKey> Buttons[] = {
		{EPlayerAction::Attack, EKeys::LeftMouseButton}, {EPlayerAction::Attack, EKeys::Gamepad_FaceButton_Left},
		{EPlayerAction::Special, EKeys::RightMouseButton}, {EPlayerAction::Special, EKeys::Gamepad_FaceButton_Top},
		{EPlayerAction::Cast, EKeys::Q}, {EPlayerAction::Cast, EKeys::Gamepad_FaceButton_Right},
		{EPlayerAction::Drift, EKeys::SpaceBar}, {EPlayerAction::Drift, EKeys::Gamepad_FaceButton_Bottom},
		{EPlayerAction::Interact, EKeys::E}, {EPlayerAction::Interact, EKeys::Gamepad_RightShoulder}};

	FInputFixture Fixture;
	for (const TPair<EPlayerAction, FKey>& Button : Buttons)
	{
		Fixture.Received.Reset();
		Fixture.Send(Button.Value, IE_Pressed);
		Fixture.TestWorld.Run(0.5);
		Fixture.Send(Button.Value, IE_Released);
		TestEqual(Button.Value.ToString() + TEXT(" sends its action once, even when held"), Fixture.Count(Button.Key), 1);
		TestEqual(Button.Value.ToString() + TEXT(" sends nothing else"), Fixture.Received.Num(), 1);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInputMoveTest, "Unburied.Foundations.Input.Move", TestFlags)

bool FInputMoveTest::RunTest(const FString& Parameters)
{
	FInputFixture Fixture;
	const auto Check = [this, &Fixture](const TCHAR* What, const FVector2D& Expected)
	{
		TestTrue(FString::Printf(TEXT("%s: expected %s, got %s"), What, *Expected.ToString(), *Fixture.Last(EPlayerAction::Move).ToString()),
			Fixture.Last(EPlayerAction::Move).Equals(Expected, 0.001));
	};

	// The camera looks along X, so up on the screen is X and right is Y.
	const TPair<FKey, FVector2D> Keys[] = {
		{EKeys::W, FVector2D(1.0, 0.0)}, {EKeys::S, FVector2D(-1.0, 0.0)}, {EKeys::D, FVector2D(0.0, 1.0)}, {EKeys::A, FVector2D(0.0, -1.0)}};
	for (const TPair<FKey, FVector2D>& Key : Keys)
	{
		Fixture.Send(Key.Key, IE_Pressed);
		Check(*Key.Key.ToString(), Key.Value);
		Fixture.Send(Key.Key, IE_Released);
		Check(TEXT("Letting go stops"), FVector2D::ZeroVector);
	}

	Fixture.Send(EKeys::W, IE_Pressed);
	Fixture.Send(EKeys::D, IE_Pressed);
	Check(TEXT("Diagonal is not faster"), FVector2D(1.0, 1.0).GetSafeNormal());
	Fixture.Send(EKeys::D, IE_Released);
	Fixture.Send(EKeys::W, IE_Released);

	Fixture.Send(EKeys::Gamepad_LeftY, IE_Axis, 1.0f);
	Check(TEXT("Left stick up"), FVector2D(1.0, 0.0));
	Fixture.Send(EKeys::Gamepad_LeftY, IE_Axis, 0.0f);
	Check(TEXT("Left stick at rest"), FVector2D::ZeroVector);

	// With the camera turned a quarter to the right, up on the screen is Y.
	Fixture.Controller.SetControlRotation(FRotator(0.0, 90.0, 0.0));
	Fixture.TestWorld.Run(0.1);
	Fixture.Send(EKeys::W, IE_Pressed);
	Check(TEXT("W with a turned camera"), FVector2D(0.0, 1.0));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInputAimTest, "Unburied.Foundations.Input.Aim", TestFlags)

bool FInputAimTest::RunTest(const FString& Parameters)
{
	FInputFixture Fixture;
	const auto Check = [this, &Fixture](const TCHAR* What, const FVector2D& Expected)
	{
		TestTrue(FString::Printf(TEXT("%s: expected %s, got %s"), What, *Expected.ToString(), *Fixture.Last(EPlayerAction::Aim).ToString()),
			Fixture.Last(EPlayerAction::Aim).Equals(Expected, 0.001));
	};

	Fixture.Controller.MouseOverWorld = FVector2D(300.0, 0.0);
	Fixture.TestWorld.Step();
	Check(TEXT("Mouse"), FVector2D(1.0, 0.0));

	Fixture.Send(EKeys::Gamepad_RightX, IE_Axis, 1.0f);
	Check(TEXT("Right stick"), FVector2D(0.0, 1.0));
	Fixture.Send(EKeys::Gamepad_RightX, IE_Axis, 0.0f);
	Fixture.TestWorld.Run(0.1);
	Check(TEXT("A still mouse does not take over from the stick"), FVector2D(0.0, 1.0));

	Fixture.Controller.MouseOverWorld = FVector2D(0.0, -300.0);
	Fixture.Send(EKeys::LeftMouseButton, IE_Pressed);
	Check(TEXT("Moving the mouse takes over"), FVector2D(0.0, -1.0));
	TestTrue(TEXT("A click comes after the aim of the same step"), Fixture.Received.Last().Action == EPlayerAction::Attack);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInputEarlyPressTest, "Unburied.Foundations.Input.EarlyPress", TestFlags)

bool FInputEarlyPressTest::RunTest(const FString& Parameters)
{
	/** Presses Attack this long before it is allowed, and returns how often it then happens. */
	const auto PressEarly = [](double Early, bool bThenDrift)
	{
		FTestWorld TestWorld(1);
		ATestFighter& Character = TestWorld.Spawn<ATestFighter>(FVector(0.0, 0.0, 100.0));
		bool bAllowed = false;
		TArray<EPlayerAction> Done;
		Character.Commands->SetHandler([&](const FPlayerCommand& Command)
		{
			if (bAllowed)
			{
				Done.Add(Command.Action);
			}
			return bAllowed;
		});

		Character.Commands->SendCommand({EPlayerAction::Attack});
		if (bThenDrift)
		{
			Character.Commands->SendCommand({EPlayerAction::Drift});
		}
		TestWorld.Run(Early);
		bAllowed = true;
		TestWorld.Run(1.0);
		return Done;
	};

	TestTrue(TEXT("0.1 seconds early happens once"), PressEarly(0.1, false) == TArray{EPlayerAction::Attack});
	TestTrue(TEXT("0.2 seconds early is forgotten"), PressEarly(0.2, false).IsEmpty());
	TestTrue(TEXT("Only the latest early press counts"), PressEarly(0.1, true) == TArray{EPlayerAction::Drift});
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInputNoDeviceTest, "Unburied.Foundations.Input.NoDevice", TestFlags)

bool FInputNoDeviceTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(1);
	ATestFighter& Character = TestWorld.Spawn<ATestFighter>(FVector(0.0, 0.0, 100.0));
	TArray<FScriptedCommand> Script;
	TArray<EPlayerAction> Expected;
	TArray<EPlayerAction> Received;
	for (int32 Index = 0; Index < static_cast<int32>(EPlayerAction::Count); ++Index)
	{
		Expected.Add(static_cast<EPlayerAction>(Index));
		Script.Add({Index * 0.1, {Expected.Last()}});
	}
	Character.Commands->SetHandler([&Received](const FPlayerCommand& Command) { Received.Add(Command.Action); return true; });

	TestWorld.Run(1.0, Script, Character.Commands);
	TestTrue(TEXT("Every action arrived, in order"), Received == Expected);
	return true;
}

#endif
