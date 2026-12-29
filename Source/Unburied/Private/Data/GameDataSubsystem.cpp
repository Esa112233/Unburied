#include "Data/GameDataSubsystem.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "Misc/Paths.h"

DEFINE_LOG_CATEGORY_STATIC(LogGameData, Log, All);

const FGameData& UGameDataSubsystem::Get(const UObject* WorldContext)
{
	check(WorldContext && WorldContext->GetWorld() && WorldContext->GetWorld()->GetGameInstance());
	return WorldContext->GetWorld()->GetGameInstance()->GetSubsystem<UGameDataSubsystem>()->GetData();
}

void UGameDataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Folder = FPaths::ProjectContentDir() / TEXT("Data");
	Reload();
}

bool UGameDataSubsystem::Reload()
{
	Problems = LoadGameData(Folder, Data);
	for (const FString& Problem : Problems)
	{
		UE_LOG(LogGameData, Error, TEXT("%s"), *Problem);
	}
	return Problems.IsEmpty();
}

#if WITH_EDITOR
static FAutoConsoleCommandWithWorld ReloadDataCommand(
	TEXT("Unburied.ReloadData"),
	TEXT("Reads the game's numbers from Content/Data again while playing."),
	FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
	{
		UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
		if (!GameInstance)
		{
			UE_LOG(LogGameData, Warning, TEXT("Unburied.ReloadData only works while playing."));
		}
		else if (GameInstance->GetSubsystem<UGameDataSubsystem>()->Reload())
		{
			UE_LOG(LogGameData, Display, TEXT("Game data reloaded."));
		}
	}));
#endif
