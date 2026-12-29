#include "Tests/TestFighter.h"

#if WITH_TESTS

#include "Climb/ClimbSubsystem.h"
#include "Engine/DamageEvents.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
	constexpr double Reach = 200.0;
	constexpr double DriftSpeed = 1500.0;
}

ATestFighter::ATestFighter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->bRunPhysicsWithNoController = true;
	Commands = CreateDefaultSubobject<UPlayerCommandComponent>(TEXT("Commands"));
	Commands->SetHandler([this](const FPlayerCommand& Command) { return HandleCommand(Command); });
}

void ATestFighter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bAutomatic && Target.IsValid())
	{
		MoveDirection = FVector2D(Target->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		TryAttack();
	}
	AddMovementInput(FVector(MoveDirection, 0.0));
}

float ATestFighter::TakeDamage(float Damage, const FDamageEvent& Event, AController* EventInstigator, AActor* Causer)
{
	Health = FMath::Max(0.0f, Health - Damage);
	if (Log)
	{
		Log->Add({GetWorld()->GetTimeSeconds(), CastChecked<ATestFighter>(Causer)->Label, Label, Damage});
	}
	return Damage;
}

bool ATestFighter::HandleCommand(const FPlayerCommand& Command)
{
	switch (Command.Action)
	{
	case EPlayerAction::Move:
		MoveDirection = Command.Direction;
		break;
	case EPlayerAction::Attack:
		return TryAttack();
	case EPlayerAction::Drift:
		LaunchCharacter(FVector(MoveDirection * DriftSpeed, 0.0), true, false);
		break;
	default:
		break;
	}
	return true;
}

bool ATestFighter::TryAttack()
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (Now < NextAttackTime)
	{
		return false;
	}
	if (!Target.IsValid() || GetDistanceTo(Target.Get()) > Reach)
	{
		return true; // A miss.
	}

	FRandomStream& Random = UClimbSubsystem::Get(this).GetRandom();
	NextAttackTime = Now + Random.FRandRange(0.3f, 0.9f);
	Target->TakeDamage(Random.FRandRange(5.0f, 15.0f), FDamageEvent(), nullptr, this);
	return true;
}

#endif
