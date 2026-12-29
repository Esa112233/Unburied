#pragma once

#include "CoreMinimal.h"

#if WITH_TESTS

#include "GameFramework/Character.h"
#include "Player/PlayerCommandComponent.h"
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
class ATestFighter : public ACharacter
{
	GENERATED_BODY()

public:
	ATestFighter();

	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float Damage, const FDamageEvent& Event, AController* EventInstigator, AActor* Causer) override;

	UPROPERTY()
	TObjectPtr<UPlayerCommandComponent> Commands;

	FString Label;
	bool bAutomatic = false;
	float Health = 1000.0f;

	/** Set these two after spawning. The log collects the damage that this fighter takes. */
	TWeakObjectPtr<ATestFighter> Target;
	TArray<FTestDamageEvent>* Log = nullptr;

private:
	/** Both return false if it is too soon after the last attack. */
	bool HandleCommand(const FPlayerCommand& Command);
	bool TryAttack();

	FVector2D MoveDirection = FVector2D::ZeroVector;
	double NextAttackTime = 0.0;
};

#endif
