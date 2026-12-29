#include "View/FixedCameraManager.h"

#include "Data/GameDataSubsystem.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "View/Wall.h"

void AFixedCameraManager::UpdateViewTarget(FTViewTarget& OutTarget, float DeltaTime)
{
	const APawn* Character = Cast<APawn>(OutTarget.Target);
	if (!Character)
	{
		Super::UpdateViewTarget(OutTarget, DeltaTime);
		return;
	}

	const FCameraData& Data = UGameDataSubsystem::Get(this).View.Camera;
	const bool bJump = Followed != Character || Data.FollowTime <= 0.0f;
	Focus = bJump ? Character->GetActorLocation() : FMath::Lerp(Focus, Character->GetActorLocation(), 1.0 - FMath::Exp(-DeltaTime / Data.FollowTime));
	Followed = OutTarget.Target;

	OutTarget.POV.Rotation = FRotator(-Data.AngleDown, Data.Turn, 0.0);
	OutTarget.POV.Location = Focus - OutTarget.POV.Rotation.Vector() * Data.Distance * 100.0;
	OutTarget.POV.FOV = Data.FieldOfView;

	FadeWalls(OutTarget.POV.Location, *Character, DeltaTime);
}

void AFixedCameraManager::FadeWalls(const FVector& Camera, const APawn& Character, float DeltaTime) const
{
	// Half as wide as the character, so that a wall it only stands next to does not fade.
	const FCollisionShape Shape = FCollisionShape::MakeSphere(Character.GetSimpleCollisionRadius() * 0.5f);
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByObjectType(Hits, Camera, Character.GetActorLocation(), FQuat::Identity, FCollisionObjectQueryParams(ECC_WorldStatic), Shape);

	for (TActorIterator<AWall> Wall(GetWorld()); Wall; ++Wall)
	{
		const bool bInTheWay = Hits.ContainsByPredicate([&Wall](const FHitResult& Hit) { return Hit.GetActor() == *Wall; });
		Wall->UpdateFade(bInTheWay, DeltaTime);
	}
}
