#pragma once

#include "CoreMinimal.h"

#if WITH_TESTS

#include "GameFramework/Character.h"
#include "Player/PlayerCommand.h"
#endif
#include "TestFighter.generated.h"

#if WITH_TESTS

struct FTestDamageEvent
{
	double Time = 0.0;
	FString Attacker;
	FString Victim;
	float Damage = 0.0f;

	bool operator==(const FTestDamageEvent&) const = default;
};

/**
 * A stand-in for Morrow and for enemies, so that fights can be tested before either exists.
 * It obeys player commands, or walks up to its target and hits it when bAutomatic is set.
 */
UCLASS(NotBlueprintable, Transient)
class ATestFighter : public ACharacter, public IPlayerCommandReceiver
{
	GENERATED_BODY()

public:
	ATestFighter();

	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float Damage, const FDamageEvent& Event, AController* EventInstigator, AActor* Causer) override;
	virtual void HandleCommand(const FPlayerCommand& Command) override;

	FString Label;
	bool bAutomatic = false;
	float Health = 1000.0f;

	/** Set these two after spawning. The log collects the damage that this fighter takes. */
	TWeakObjectPtr<ATestFighter> Target;
	TArray<FTestDamageEvent>* Log = nullptr;

private:
	void TryAttack();

	FVector2D MoveDirection = FVector2D::ZeroVector;
	double NextAttackTime = 0.0;
};

#endif
