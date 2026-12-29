#include "View/Wall.h"

#include "Components/StaticMeshComponent.h"
#include "Data/GameDataSubsystem.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AWall::AWall()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SolidFinder(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> FadedFinder(TEXT("/Engine/EngineDebugMaterials/M_SimpleTranslucent"));
	SolidMaterial = SolidFinder.Object;
	FadedMaterial = FadedFinder.Object;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetStaticMesh(Cube.Object);
	Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	Mesh->CanCharacterStepUpOn = ECB_No; // Otherwise characters climb walls lower than half a metre.
	SetRootComponent(Mesh);
}

void AWall::BeginPlay()
{
	Super::BeginPlay();

	const FLinearColor Colour(UGameDataSubsystem::Get(this).View.Colours.Wall);
	Solid = UMaterialInstanceDynamic::Create(SolidMaterial, this);
	Solid->SetVectorParameterValue(TEXT("Color"), Colour);
	Faded = UMaterialInstanceDynamic::Create(FadedMaterial, this);
	Mesh->SetMaterial(0, Solid);
}

void AWall::SetSize(const FVector& Size)
{
	Mesh->SetWorldScale3D(Size / 100.0);
}

void AWall::UpdateFade(bool bInTheWay, float DeltaTime)
{
	const FViewData& Data = UGameDataSubsystem::Get(this).View;
	const float Target = bInTheWay ? Data.WallFade.Opacity : 1.0f;
	if (Opacity == Target)
	{
		return;
	}

	const float Step = Data.WallFade.Time > 0.0f ? (1.0f - Data.WallFade.Opacity) * DeltaTime / Data.WallFade.Time : 1.0f;
	Opacity = Opacity < Target ? FMath::Min(Opacity + Step, Target) : FMath::Max(Opacity - Step, Target);
	Faded->SetVectorParameterValue(TEXT("Color"), FLinearColor(Data.Colours.Wall).CopyWithNewOpacity(Opacity));
	Mesh->SetMaterial(0, Opacity < 1.0f ? Faded : Solid);
}
