#pragma once

#include "GameFramework/Character.h"
#include "Morrow.generated.h"

class UPlayerCommandComponent;
class UShapeBodyComponent;

/** The player's character. */
UCLASS()
class AMorrow : public ACharacter
{
	GENERATED_BODY()

public:
	AMorrow();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UPlayerCommandComponent> Commands;

	UPROPERTY()
	TObjectPtr<UShapeBodyComponent> Body;
};
