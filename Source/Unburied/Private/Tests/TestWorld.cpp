#include "Tests/TestWorld.h"

#if WITH_TESTS

#include "Climb/ClimbSubsystem.h"
#include "Components/BoxComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/GameModeBase.h"

FTestWorld::FTestWorld(int32 Seed)
{
	GameInstance.Reset(NewObject<UGameInstance>(GEngine));
	GameInstance->InitializeStandalone();
	World.Reset(GameInstance->GetWorld());
	UClimbSubsystem::Get(World.Get()).StartClimb(Seed);

	const FURL Url;
	World->SetGameMode(Url);
	World->InitializeActorsForPlay(Url);
	World->BeginPlay();

	const FVector FloorHalfSize(10000.0, 10000.0, 50.0);
	AActor& Floor = Spawn<AActor>(FVector::ZeroVector);
	UBoxComponent* Box = NewObject<UBoxComponent>(&Floor);
	Box->SetBoxExtent(FloorHalfSize);
	Box->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	Box->SetWorldLocation(FVector(0.0, 0.0, -FloorHalfSize.Z));
	Floor.SetRootComponent(Box);
	Box->RegisterComponent();
}

FTestWorld::~FTestWorld()
{
	while (GameInstance->GetNumLocalPlayers() > 0)
	{
		GameInstance->RemoveLocalPlayer(GameInstance->GetLocalPlayerByIndex(0));
	}
	World->EndPlay(EEndPlayReason::Quit);
	GEngine->DestroyWorldContext(World.Get());
	World->DestroyWorld(false);
	GameInstance->Shutdown();
}

FVector FTestWorld::RandomPoint(double HalfSize, double Height) const
{
	FRandomStream& Random = UClimbSubsystem::Get(World.Get()).GetRandom();
	const double X = Random.FRandRange(-HalfSize, HalfSize);
	const double Y = Random.FRandRange(-HalfSize, HalfSize);
	return FVector(X, Y, Height);
}

APlayerController& FTestWorld::AddPlayer(TSubclassOf<APlayerController> ControllerClass, APawn* Character)
{
	World->GetAuthGameMode()->PlayerControllerClass = ControllerClass;

	// UGameInstance::CreateLocalPlayer does the same, but needs a window.
	ULocalPlayer* Player = NewObject<ULocalPlayer>(GEngine, GEngine->LocalPlayerClass);
	GameInstance->AddLocalPlayer(Player, FPlatformUserId::CreateFromInternalId(0));
	FString Error;
	verifyf(Player->SpawnPlayActor(FString(), Error, World.Get()), TEXT("%s"), *Error);

	APlayerController& Controller = *Player->GetPlayerController(World.Get());
	if (Character)
	{
		Controller.GetPawn()->Destroy(); // Morrow, who would otherwise stand in the way.
		Controller.Possess(Character);
	}
	return Controller;
}

void FTestWorld::Step()
{
	// Timers fire at most once per engine frame, so each step has to count as a frame.
	++GFrameCounter;
	World->Tick(LEVELTICK_All, 1.0f / StepsPerSecond);
}

void FTestWorld::Run(double Seconds, TConstArrayView<FScriptedCommand> Script, UPlayerCommandComponent* Receiver)
{
	check(Script.IsEmpty() || Receiver);

	const int32 Steps = FMath::RoundToInt32(Seconds * StepsPerSecond);
	for (int32 Index = 0; Index < Steps; ++Index)
	{
		for (const FScriptedCommand& Entry : Script)
		{
			if (FMath::RoundToInt32(Entry.Time * StepsPerSecond) == Index)
			{
				Receiver->SendCommand(Entry.Command);
			}
		}
		Step();
	}
}

#endif
