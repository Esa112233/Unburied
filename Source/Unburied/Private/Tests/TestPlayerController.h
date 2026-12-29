#pragma once

#include "CoreMinimal.h"

#if WITH_TESTS

#include "Player/UnburiedPlayerController.h"
#endif
#include "TestPlayerController.generated.h"

#if WITH_TESTS

/** The real player controller, with a pretend mouse, because tests have no window. */
UCLASS(NotBlueprintable, Transient)
class ATestPlayerController : public AUnburiedPlayerController
{
	GENERATED_BODY()

public:
	/** The mouse points straight down at this place. Unset means there is no mouse. */
	TOptional<FVector2D> MouseOverWorld;

protected:
	virtual bool FindMouse(FVector2D& OutScreen, FVector& OutOrigin, FVector& OutDirection) const override
	{
		if (!MouseOverWorld)
		{
			return false;
		}
		OutScreen = *MouseOverWorld;
		OutOrigin = FVector(*MouseOverWorld, 2000.0);
		OutDirection = FVector::DownVector;
		return true;
	}
};

#endif
