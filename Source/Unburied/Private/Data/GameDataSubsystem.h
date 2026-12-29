#pragma once

#include "Data/GameData.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameDataSubsystem.generated.h"

/** Holds the game's numbers, read from Content/Data each time the game starts. */
UCLASS()
class UGameDataSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/**
	 * The numbers for the game that this object is in. Read them when they are needed instead
	 * of keeping copies, so that Unburied.ReloadData changes them while playing.
	 */
	static const FGameData& Get(const UObject* WorldContext);

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Reads the files again. If any has a problem, logs it and keeps the numbers from before. */
	bool Reload();

	/** What went wrong the last time the files were read. Empty if all is well. */
	const TArray<FString>& GetProblems() const { return Problems; }

	const FGameData& GetData() const { return Data; }

	/** Where the files are. Tests change it, so that they never touch the real ones. */
	FString Folder;

private:
	FGameData Data;
	TArray<FString> Problems;
};
