#include "UnburiedGameInstance.h"

#include "Data/GameDataSubsystem.h"
#include "JsonObjectConverter.h"
#include "Misc/MessageDialog.h"
#include "Misc/OutputDeviceRedirector.h"

DEFINE_LOG_CATEGORY_STATIC(LogUnburied, Log, All);

void UUnburiedGameInstance::Init()
{
	Super::Init();

	const FString Problems = DescribeDataProblems();
	if (Problems.IsEmpty())
	{
		// Tools/CheckPackage.ps1 compares this line between the editor and a packaged build.
		FString Values;
		FJsonObjectConverter::UStructToJsonObjectString(GetSubsystem<UGameDataSubsystem>()->GetData(), Values, 0, 0, 0, nullptr, false);
		UE_LOG(LogUnburied, Display, TEXT("Game data: %s"), *Values);
	}
	else if (!GIsEditor)
	{
		UE_LOG(LogUnburied, Error, TEXT("%s"), *Problems);
		FMessageDialog::Open(EAppMsgType::Ok, FText::FromString(Problems));
		GLog->Flush();
		FPlatformMisc::RequestExitWithStatus(true, 1);
	}
}

#if WITH_EDITOR
FGameInstancePIEResult UUnburiedGameInstance::InitializeForPlayInEditor(int32 PIEInstanceIndex, const FGameInstancePIEParameters& Params)
{
	const FGameInstancePIEResult Result = Super::InitializeForPlayInEditor(PIEInstanceIndex, Params);
	const FString Problems = DescribeDataProblems();

	// The editor shows this message and does not start playing.
	return Result.IsSuccess() && !Problems.IsEmpty() ? FGameInstancePIEResult::Failure(FText::FromString(Problems)) : Result;
}
#endif

FString UUnburiedGameInstance::DescribeDataProblems() const
{
	const TArray<FString>& Problems = GetSubsystem<UGameDataSubsystem>()->GetProblems();
	return Problems.IsEmpty() ? FString() : TEXT("The game cannot start, because of a problem in Content/Data.\n\n") + FString::Join(Problems, TEXT("\n"));
}
