#include "Player/Morrow.h"

#include "Components/CapsuleComponent.h"
#include "Data/GameDataSubsystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/PlayerCommandComponent.h"
#include "View/ShapeBodyComponent.h"

AMorrow::AMorrow()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationYaw = false;
	Commands = CreateDefaultSubobject<UPlayerCommandComponent>(TEXT("Commands"));
	Commands->SetHandler([this](const FPlayerCommand& Command) { return HandleCommand(Command); });
	Body = CreateDefaultSubobject<UShapeBodyComponent>(TEXT("Body"));
	Body->SetupAttachment(GetCapsuleComponent());

	UCharacterMovementComponent& Movement = *GetCharacterMovement();
	Movement.bUseSeparateBrakingFriction = true;
	Movement.BrakingFriction = 0.0f; // Slows down evenly, by BrakingDecelerationWalking alone.
	Movement.bTickBeforeOwner = false; // Tick comes first, so that a command moves Morrow in the same frame.
}

void AMorrow::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->AddTickPrerequisiteActor(this);
	Body->Build(UGameDataSubsystem::Get(this).View.Colours.Morrow, GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
}

void AMorrow::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Read every frame, so that Unburied.ReloadData works while playing.
	const FPlayerMoveData& Data = UGameDataSubsystem::Get(this).Player.Move;
	UCharacterMovementComponent& Movement = *GetCharacterMovement();
	Movement.MaxWalkSpeed = Data.Speed * 100.0f;
	Movement.MaxAcceleration = Movement.MaxWalkSpeed / FMath::Max(Data.TimeToFullSpeed, UE_KINDA_SMALL_NUMBER);
	Movement.BrakingDecelerationWalking = Movement.MaxAcceleration;
	AddMovementInput(FVector(MoveDirection, 0.0));

	const FVector2D& Facing = bAttacking && !AimDirection.IsZero() ? AimDirection : MoveDirection;
	if (!Facing.IsZero())
	{
		SetActorRotation(FVector(Facing, 0.0).Rotation());
	}
}

bool AMorrow::HandleCommand(const FPlayerCommand& Command)
{
	switch (Command.Action)
	{
	case EPlayerAction::Move:
		MoveDirection = Command.Direction;
		break;
	case EPlayerAction::Aim:
		AimDirection = Command.Direction;
		break;
	default:
		break;
	}
	return true;
}
