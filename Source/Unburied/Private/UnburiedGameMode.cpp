#include "UnburiedGameMode.h"

#include "Player/Morrow.h"
#include "Player/UnburiedPlayerController.h"

AUnburiedGameMode::AUnburiedGameMode()
{
	DefaultPawnClass = AMorrow::StaticClass();
	PlayerControllerClass = AUnburiedPlayerController::StaticClass();
}
