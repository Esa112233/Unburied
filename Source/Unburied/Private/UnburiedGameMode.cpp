#include "UnburiedGameMode.h"

#include "Player/UnburiedPlayerController.h"

AUnburiedGameMode::AUnburiedGameMode()
{
	PlayerControllerClass = AUnburiedPlayerController::StaticClass();
}
