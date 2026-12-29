#include "CoreMinimal.h"

#if WITH_TESTS

// Console commands that set up a scene to look at, for the checks that need a person.
// Add the word "shot" to also save a picture in Saved/Screenshots.

#include "Data/GameDataSubsystem.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "Tests/TestRoom.h"
#include "TimerManager.h"
#include "View/ShapeBodyComponent.h"
#include "View/Wall.h"

namespace
{
	/** A place on the floor near the player, measured in metres to the right and up on the screen. */
	FVector OnScreen(const APawn& Player, double Right, double Up)
	{
		const FRotator Camera(0.0, UGameDataSubsystem::Get(&Player).View.Camera.Turn, 0.0);
		return Player.GetActorLocation() + Camera.RotateVector(FVector(Up, Right, 0.0) * 100.0);
	}

	/** Waits a second first, so that the camera and the fading have settled. */
	void SavePicture(const TArray<FString>& Args, UWorld* World)
	{
		if (Args.Contains(TEXT("shot")))
		{
			FTimerHandle Timer;
			World->GetTimerManager().SetTimer(Timer, FTimerDelegate::CreateWeakLambda(World, [World] { World->GetFirstPlayerController()->ConsoleCommand(TEXT("HighResShot 1920x1080")); }), 1.0f, false);
		}
	}

	APawn* FindPlayer(UWorld* World)
	{
		const APlayerController* Controller = World ? World->GetFirstPlayerController() : nullptr;
		return Controller ? Controller->GetPawn() : nullptr;
	}

	/** Every kind of character, one kind to a row, each facing eight ways. */
	void ShowCharacters(const TArray<FString>& Args, UWorld* World)
	{
		APawn* Player = FindPlayer(World);
		if (!Player)
		{
			return;
		}
		Player->SetActorHiddenInGame(true);

		const FColoursData& Colours = UGameDataSubsystem::Get(World).View.Colours;
		const FColor Kinds[] = {Colours.Morrow, Colours.Soldier, Colours.Crawler, Colours.Tendril, Colours.Tenant};
		for (int32 Row = 0; Row < 5; ++Row)
		{
			for (int32 Column = 0; Column < 8; ++Column)
			{
				AActor* Actor = World->SpawnActor<AActor>();
				UShapeBodyComponent* Body = NewObject<UShapeBodyComponent>(Actor);
				Actor->SetRootComponent(Body);
				Body->RegisterComponent();
				Body->Build(Kinds[Row], Player->GetSimpleCollisionRadius(), Player->GetSimpleCollisionHalfHeight());
				Actor->SetActorLocationAndRotation(OnScreen(*Player, (Column - 3.5) * 2.0, (2 - Row) * 2.3), FRotator(0.0, Column * 45.0, 0.0));
			}
		}
		SavePicture(Args, World);
	}

	/** One wall that hides Morrow and should fade, and one behind that should not. */
	void ShowWalls(const TArray<FString>& Args, UWorld* World)
	{
		if (const APawn* Player = FindPlayer(World))
		{
			for (const double Up : {-1.5, 1.5})
			{
				const FRotator Turn(0.0, UGameDataSubsystem::Get(World).View.Camera.Turn, 0.0);
				World->SpawnActor<AWall>(OnScreen(*Player, 0.0, Up), Turn)->SetSize(FVector(30.0, 500.0, 300.0));
			}
			SavePicture(Args, World);
		}
	}

	/** A 14 by 14 metre room around Morrow to walk in. */
	void ShowRoom(const TArray<FString>& Args, UWorld* World)
	{
		if (const APawn* Player = FindPlayer(World))
		{
			SpawnTestRoom(*World, Player->GetActorLocation() - FVector(0.0, 0.0, Player->GetSimpleCollisionHalfHeight()), 1400.0, 200.0);
			SavePicture(Args, World);
		}
	}

	FAutoConsoleCommandWithWorldAndArgs ShowCharactersCommand(TEXT("Unburied.ShowCharacters"), TEXT("Shows every kind of character facing eight ways."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&ShowCharacters));
	FAutoConsoleCommandWithWorldAndArgs ShowWallsCommand(TEXT("Unburied.ShowWalls"), TEXT("Puts one wall in front of Morrow and one behind."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&ShowWalls));
	FAutoConsoleCommandWithWorldAndArgs ShowRoomCommand(TEXT("Unburied.ShowRoom"), TEXT("Puts four walls around Morrow, to try walking in a room."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&ShowRoom));
}

#endif
