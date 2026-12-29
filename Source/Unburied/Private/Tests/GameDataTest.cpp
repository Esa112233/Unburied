#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Data/GameDataSubsystem.h"
#include "Engine/Engine.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Guid.h"
#include "Misc/Paths.h"
#include "Tests/TestWorld.h"

namespace
{
	constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;

	/** A copy of Content/Data that a test may change. It is deleted afterwards. */
	class FDataCopy
	{
	public:
		FDataCopy()
			: Folder(FPaths::ProjectSavedDir() / TEXT("Tests") / FGuid::NewGuid().ToString())
		{
			for (const TCHAR* Name : {TEXT("Player"), TEXT("Enemies"), TEXT("Rooms"), TEXT("Scars"), TEXT("Tenant"), TEXT("View")})
			{
				const FString File = FString(Name) + TEXT(".json");
				verify(IFileManager::Get().Copy(*(Folder / File), *(FPaths::ProjectContentDir() / TEXT("Data") / File)) == COPY_OK);
			}
		}

		~FDataCopy() { IFileManager::Get().DeleteDirectory(*Folder, false, true); }

		/** Replaces the first match only. Stops the test if there is none. */
		void Replace(const FString& File, const FString& From, const FString& To) const
		{
			FString Text;
			verify(FFileHelper::LoadFileToString(Text, *(Folder / File)));
			const int32 Start = Text.Find(From, ESearchCase::CaseSensitive);
			check(Start != INDEX_NONE);
			Text = Text.Left(Start) + To + Text.Mid(Start + From.Len());
			verify(FFileHelper::SaveStringToFile(Text, *(Folder / File)));
		}

		const FString Folder;
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGameDataValidTest, "Unburied.Foundations.GameData.RealFilesAreValid", TestFlags)

bool FGameDataValidTest::RunTest(const FString& Parameters)
{
	FGameData Data;
	for (const FString& Problem : LoadGameData(FPaths::ProjectContentDir() / TEXT("Data"), Data))
	{
		AddError(Problem);
	}

	// One value from each file, to show that it reached the struct.
	TestTrue(TEXT("Player.json was read"), Data.Player.MaxHealth > 0.0f && !Data.Player.Attack.Hits.IsEmpty() && Data.Player.Attack.Hits[0].Damage > 0.0f);
	TestTrue(TEXT("Enemies.json was read"), Data.Enemies.Soldier.MaxHealth > 0.0f);
	TestTrue(TEXT("Rooms.json was read"), Data.Rooms.EncountersPerClimb > 0);
	TestTrue(TEXT("Scars.json was read"), Data.Scars.CleanCut.FirstHitDamage > 0.0f);
	TestTrue(TEXT("Tenant.json was read"), Data.Tenant.Counters.Contains(TEXT("Sword")) && Data.Tenant.Counters[TEXT("Sword")].Damage > 0.0f);
	TestEqual(TEXT("View.json was read"), Data.View.Colours.Morrow.A, static_cast<uint8>(255));
	TestTrue(TEXT("Colours are read"), Data.View.Colours.Morrow != Data.View.Colours.Soldier);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGameDataInvalidTest, "Unburied.Foundations.GameData.ProblemsNameFileAndField", TestFlags)

bool FGameDataInvalidTest::RunTest(const FString& Parameters)
{
	struct FCase
	{
		const TCHAR* File;
		const TCHAR* From;
		const TCHAR* To;
		TArray<FString> Expected;
	};
	const FCase Cases[] = {
		// A misspelled field in each file.
		{TEXT("Player.json"), TEXT("\"TimeToFullSpeed\""), TEXT("\"TimeToFulSpeed\""),
			{TEXT("Player.json: Move.TimeToFullSpeed is missing"), TEXT("Player.json: Move.TimeToFulSpeed is not a known field. Is it misspelled?")}},
		{TEXT("Enemies.json"), TEXT("\"BlockAngle\""), TEXT("\"BlokAngle\""),
			{TEXT("Enemies.json: Soldier.BlockAngle is missing"), TEXT("Enemies.json: Soldier.BlokAngle is not a known field. Is it misspelled?")}},
		{TEXT("Rooms.json"), TEXT("\"Rewards\""), TEXT("\"Reward\""),
			{TEXT("Rooms.json: Rewards is missing"), TEXT("Rooms.json: Reward is not a known field. Is it misspelled?")}},
		{TEXT("Scars.json"), TEXT("\"KillHeal\""), TEXT("\"KilHeal\""),
			{TEXT("Scars.json: Ragged.KillHeal is missing"), TEXT("Scars.json: Ragged.KilHeal is not a known field. Is it misspelled?")}},
		{TEXT("Tenant.json"), TEXT("\"AttacksTaken\""), TEXT("\"AttackTaken\""),
			{TEXT("Tenant.json: Counters.Sword.AttacksTaken is missing"), TEXT("Tenant.json: Counters.Sword.AttackTaken is not a known field. Is it misspelled?")}},
		{TEXT("View.json"), TEXT("\"FollowTime\""), TEXT("\"FolowTime\""),
			{TEXT("View.json: Camera.FollowTime is missing"), TEXT("View.json: Camera.FolowTime is not a known field. Is it misspelled?")}},

		// Other mistakes.
		{TEXT("View.json"), TEXT("\"#1565FF\""), TEXT("\"blue\""), {TEXT("View.json: Colours.Morrow must be a colour such as \"#1565FF\"")}},
		{TEXT("Player.json"), TEXT("{ \"Damage\": 35 }"), TEXT("{ }"), {TEXT("Player.json: Attack.Hits[2].Damage is missing")}},
		{TEXT("Player.json"), TEXT("\"Speed\": 6"), TEXT("\"Speed\": \"fast\""), {TEXT("Player.json: Move.Speed must be a number")}},
		{TEXT("Player.json"), TEXT("\"Speed\": 6"), TEXT("\"Speed\": -6"), {TEXT("Player.json: Move.Speed must not be negative")}},
		{TEXT("Player.json"), TEXT("\"Charges\": 1"), TEXT("\"Charges\": 1.5"), {TEXT("Player.json: Drift.Charges must be a whole number")}},
	};

	for (const FCase& Case : Cases)
	{
		const FDataCopy Copy;
		Copy.Replace(Case.File, Case.From, Case.To);

		FGameData Data;
		const TArray<FString> Problems = LoadGameData(Copy.Folder, Data);
		TestEqual(FString::Printf(TEXT("%s with %s"), Case.File, Case.To), FString::Join(Problems, TEXT("\n")), FString::Join(Case.Expected, TEXT("\n")));
		TestEqual(TEXT("Nothing is loaded from a set with a problem"), Data.Player.MaxHealth, 0.0f);
	}

	const FDataCopy Copy;
	Copy.Replace(TEXT("Rooms.json"), TEXT("{"), TEXT(""));
	IFileManager::Get().Delete(*(Copy.Folder / TEXT("Scars.json")));
	FGameData Data;
	AddExpectedError(TEXT("Failed to read file"), EAutomationExpectedErrorFlags::Contains, -1);
	const TArray<FString> Problems = LoadGameData(Copy.Folder, Data);
	if (TestEqual(TEXT("Number of broken files"), Problems.Num(), 2))
	{
		TestTrue(TEXT("Bad JSON names the file"), Problems[0].StartsWith(TEXT("Rooms.json: the file is not valid JSON")));
		TestEqual(TEXT("A missing file is named"), Problems[1], FString(TEXT("Scars.json: the file cannot be read")));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGameDataReloadTest, "Unburied.Foundations.GameData.ReloadWhilePlaying", TestFlags)

bool FGameDataReloadTest::RunTest(const FString& Parameters)
{
	const FDataCopy Copy;
	FTestWorld TestWorld(1);
	UWorld* World = &TestWorld.GetWorld();
	World->GetGameInstance()->GetSubsystem<UGameDataSubsystem>()->Folder = Copy.Folder;

	Copy.Replace(TEXT("Player.json"), TEXT("\"MaxHealth\": "), TEXT("\"MaxHealth\": 9"));
	const float Before = UGameDataSubsystem::Get(World).Player.MaxHealth;
	TestTrue(TEXT("The command exists"), GEngine->Exec(World, TEXT("Unburied.ReloadData")));
	const float After = UGameDataSubsystem::Get(World).Player.MaxHealth;
	TestTrue(TEXT("The new value is used"), After > Before);

	AddExpectedError(TEXT("Player.json: MaxHealth is missing"), EAutomationExpectedErrorFlags::Contains, 1);
	AddExpectedError(TEXT("Player.json: MaxHelth is not a known field"), EAutomationExpectedErrorFlags::Contains, 1);
	Copy.Replace(TEXT("Player.json"), TEXT("\"MaxHealth\""), TEXT("\"MaxHelth\""));
	GEngine->Exec(World, TEXT("Unburied.ReloadData"));
	TestEqual(TEXT("A broken file keeps the numbers from before"), UGameDataSubsystem::Get(World).Player.MaxHealth, After);
	return true;
}

#endif
