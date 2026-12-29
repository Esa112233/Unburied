#pragma once

#include "GameFramework/Character.h"
#include "Morrow.generated.h"

class UPlayerCommandComponent;
class UShapeBodyComponent;
struct FPlayerCommand;

/** The player's character. Walks where the commands say, and turns to face the way it goes. */
UCLASS()
class AMorrow : public ACharacter
{
	GENERATED_BODY()

public:
	AMorrow();

	virtual void Tick(float DeltaSeconds) override;

	/** Set by each attack while it lasts. Morrow then faces the aim direction instead of the movement direction. */
	void SetAttacking(bool bInAttacking) { bAttacking = bInAttacking; }

protected:
	virtual void BeginPlay() override;

private:
	bool HandleCommand(const FPlayerCommand& Command);

	UPROPERTY()
	TObjectPtr<UPlayerCommandComponent> Commands;

	UPROPERTY()
	TObjectPtr<UShapeBodyComponent> Body;

	/** World X and Y, up to 1 long. */
	FVector2D MoveDirection = FVector2D::ZeroVector;
	FVector2D AimDirection = FVector2D::ZeroVector;
	bool bAttacking = false;
};
