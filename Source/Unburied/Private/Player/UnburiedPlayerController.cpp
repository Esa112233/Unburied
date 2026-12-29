#include "Player/UnburiedPlayerController.h"

#include "Camera/PlayerCameraManager.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Player/PlayerCommandComponent.h"
#include "View/FixedCameraManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogUnburiedInput, Log, All);

namespace
{
	const TCHAR* const ActionNames[] = {TEXT("Move"), TEXT("Aim"), TEXT("Attack"), TEXT("Special"), TEXT("Cast"), TEXT("Drift"), TEXT("Interact")};
	static_assert(UE_ARRAY_COUNT(ActionNames) == static_cast<int32>(EPlayerAction::Count));
}

AUnburiedPlayerController::AUnburiedPlayerController()
{
	bShowMouseCursor = true;
	PlayerCameraManagerClass = AFixedCameraManager::StaticClass();
}

void AUnburiedPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Keeps the cursor visible and free to move, because the player aims with it.
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AUnburiedPlayerController::CreateActions()
{
	for (const TCHAR* Name : ActionNames)
	{
		UInputAction* Action = NewObject<UInputAction>(this, Name);
		const FPlayerCommand Command{static_cast<EPlayerAction>(Actions.Num())};
		Action->ValueType = Command.IsPress() ? EInputActionValueType::Boolean : EInputActionValueType::Axis2D;
		Actions.Add(Action);
	}

	DefaultKeys = NewObject<UInputMappingContext>(this, TEXT("DefaultKeys"));
	const auto Map = [this](EPlayerAction Action, const FKey& Key) -> FEnhancedActionKeyMapping&
	{
		return DefaultKeys->MapKey(Actions[static_cast<int32>(Action)], Key);
	};

	// A key gives X = 1, which means right on the screen. Swizzle turns that into up.
	const auto MapMoveKey = [this, &Map](const FKey& Key, bool bVertical, bool bNegative)
	{
		FEnhancedActionKeyMapping& Mapping = Map(EPlayerAction::Move, Key);
		if (bNegative)
		{
			Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(DefaultKeys));
		}
		if (bVertical)
		{
			Mapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(DefaultKeys));
		}
	};
	MapMoveKey(EKeys::W, true, false);
	MapMoveKey(EKeys::S, true, true);
	MapMoveKey(EKeys::D, false, false);
	MapMoveKey(EKeys::A, false, true);
	Map(EPlayerAction::Attack, EKeys::LeftMouseButton);
	Map(EPlayerAction::Special, EKeys::RightMouseButton);
	Map(EPlayerAction::Cast, EKeys::Q);
	Map(EPlayerAction::Drift, EKeys::SpaceBar);
	Map(EPlayerAction::Interact, EKeys::E);

	Map(EPlayerAction::Move, EKeys::Gamepad_Left2D).Modifiers.Add(NewObject<UInputModifierDeadZone>(DefaultKeys));
	Map(EPlayerAction::Aim, EKeys::Gamepad_Right2D).Modifiers.Add(NewObject<UInputModifierDeadZone>(DefaultKeys));
	Map(EPlayerAction::Attack, EKeys::Gamepad_FaceButton_Left);
	Map(EPlayerAction::Special, EKeys::Gamepad_FaceButton_Top);
	Map(EPlayerAction::Cast, EKeys::Gamepad_FaceButton_Right);
	Map(EPlayerAction::Drift, EKeys::Gamepad_FaceButton_Bottom);
	Map(EPlayerAction::Interact, EKeys::Gamepad_RightShoulder);
}

void AUnburiedPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	CreateActions();

	UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(InputComponent);
	for (int32 Index = 0; Index < Actions.Num(); ++Index)
	{
		const EPlayerAction Action = static_cast<EPlayerAction>(Index);
		if (Action == EPlayerAction::Move)
		{
			Input->BindAction(Actions[Index], ETriggerEvent::Triggered, this, &ThisClass::OnMove);
			Input->BindAction(Actions[Index], ETriggerEvent::Completed, this, &ThisClass::OnMove);
		}
		else if (Action == EPlayerAction::Aim)
		{
			Input->BindAction(Actions[Index], ETriggerEvent::Triggered, this, &ThisClass::OnStickAim);
		}
		else
		{
			Input->BindAction(Actions[Index], ETriggerEvent::Started, this, &ThisClass::OnPress, Action);
		}
	}

	FModifyContextOptions Options;
	Options.bForceImmediately = true;
	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())->AddMappingContext(DefaultKeys, 0, Options);
}

void AUnburiedPlayerController::PlayerTick(float DeltaTime)
{
	// Before the buttons are read, so that a click goes where the mouse is now.
	AimAtMouse();
	Super::PlayerTick(DeltaTime);
}

void AUnburiedPlayerController::OnMove(const FInputActionValue& Value)
{
	SendCommand({EPlayerAction::Move, ScreenToWorld(Value.Get<FVector2D>().GetClampedToMaxSize(1.0))});
}

void AUnburiedPlayerController::OnStickAim(const FInputActionValue& Value)
{
	bAimWithMouse = false;
	SendCommand({EPlayerAction::Aim, ScreenToWorld(Value.Get<FVector2D>().GetSafeNormal())});
}

void AUnburiedPlayerController::OnPress(EPlayerAction Action)
{
	UE_LOG(LogUnburiedInput, Verbose, TEXT("%s"), ActionNames[static_cast<int32>(Action)]);
	SendCommand({Action});
}

void AUnburiedPlayerController::AimAtMouse()
{
	FVector2D Mouse;
	FVector Origin;
	FVector Direction;
	if (!GetPawn() || !FindMouse(Mouse, Origin, Direction))
	{
		return;
	}
	if (Mouse != LastMouse)
	{
		LastMouse = Mouse;
		bAimWithMouse = true;
	}

	// Where the line from the mouse crosses the height of the character.
	const FVector Centre = GetPawn()->GetActorLocation();
	const double Distance = (Centre.Z - Origin.Z) / Direction.Z;
	if (!bAimWithMouse || !FMath::IsFinite(Distance) || Distance <= 0.0)
	{
		return;
	}
	const FVector2D Aim = FVector2D(Origin + Direction * Distance - Centre).GetSafeNormal();
	if (!Aim.IsZero())
	{
		SendCommand({EPlayerAction::Aim, Aim});
	}
}

bool AUnburiedPlayerController::FindMouse(FVector2D& OutScreen, FVector& OutOrigin, FVector& OutDirection) const
{
	return GetMousePosition(OutScreen.X, OutScreen.Y) && DeprojectScreenPositionToWorld(OutScreen.X, OutScreen.Y, OutOrigin, OutDirection);
}

FVector2D AUnburiedPlayerController::ScreenToWorld(const FVector2D& Screen) const
{
	const FRotator Camera(0.0, PlayerCameraManager ? PlayerCameraManager->GetCameraRotation().Yaw : 0.0, 0.0);
	return FVector2D(Camera.RotateVector(FVector(Screen.Y, Screen.X, 0.0)));
}

void AUnburiedPlayerController::SendCommand(const FPlayerCommand& Command) const
{
	if (UPlayerCommandComponent* Commands = GetPawn() ? GetPawn()->FindComponentByClass<UPlayerCommandComponent>() : nullptr)
	{
		Commands->SendCommand(Command);
	}
}
