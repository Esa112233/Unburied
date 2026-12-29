#include "Player/PlayerCommandComponent.h"

#include "Data/GameDataSubsystem.h"
#include "Engine/World.h"

UPlayerCommandComponent::UPlayerCommandComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerCommandComponent::SendCommand(const FPlayerCommand& Command)
{
	if (!Handler)
	{
		return;
	}
	if (!Command.IsPress())
	{
		Handler(Command);
		return;
	}

	EarlyPress.Reset();
	if (!Handler(Command))
	{
		EarlyPress = Command;
		EarlyPressTime = GetWorld()->GetTimeSeconds();
	}
}

void UPlayerCommandComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!EarlyPress)
	{
		return;
	}
	const double Age = GetWorld()->GetTimeSeconds() - EarlyPressTime;
	if (Age > UGameDataSubsystem::Get(this).Player.InputBufferTime || Handler(*EarlyPress))
	{
		EarlyPress.Reset();
	}
}
