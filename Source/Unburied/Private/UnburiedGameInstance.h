#pragma once

#include "Engine/GameInstance.h"
#include "UnburiedGameInstance.generated.h"

/** Refuses to start the game when the files in Content/Data have a problem. */
UCLASS()
class UUnburiedGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

#if WITH_EDITOR
	virtual FGameInstancePIEResult InitializeForPlayInEditor(int32 PIEInstanceIndex, const FGameInstancePIEParameters& Params) override;
#endif

private:
	/** Says what is wrong with the data files, or returns an empty string. */
	FString DescribeDataProblems() const;
};
