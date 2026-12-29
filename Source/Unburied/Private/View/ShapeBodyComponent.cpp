#include "View/ShapeBodyComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Data/GameDataSubsystem.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

UShapeBodyComponent::UShapeBodyComponent()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderFinder(TEXT("/Engine/BasicShapes/Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereFinder(TEXT("/Engine/BasicShapes/Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeFinder(TEXT("/Engine/BasicShapes/Cone"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialFinder(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	Cylinder = CylinderFinder.Object;
	Sphere = SphereFinder.Object;
	Cone = ConeFinder.Object;
	Material = MaterialFinder.Object;
}

void UShapeBodyComponent::Build(const FColor& Colour, float Radius, float HalfHeight)
{
	// Proportions of the drawing. The game's rules only use the capsule.
	const double Width = Radius * 2.0;
	const double BodyHeight = HalfHeight * 1.4;
	const double HeadHeight = HalfHeight - Radius;
	AddShape(Cylinder, Colour, FVector(0.0, 0.0, BodyHeight * 0.5 - HalfHeight), FRotator::ZeroRotator, FVector(Width, Width, BodyHeight));
	AddShape(Sphere, Colour, FVector(0.0, 0.0, HeadHeight), FRotator::ZeroRotator, FVector(Width));

	// The cone points up, so it is tipped forward. It is long enough to show past the head from behind.
	const double BeakLength = Width * 1.6;
	const FColor Front = UGameDataSubsystem::Get(this).View.Colours.Front;
	AddShape(Cone, Front, FVector(BeakLength * 0.5, 0.0, HeadHeight + Radius * 0.4), FRotator(-90.0, 0.0, 0.0), FVector(Width * 0.7, Width * 0.7, BeakLength));
}

void UShapeBodyComponent::AddShape(UStaticMesh* Shape, const FColor& Colour, const FVector& Location, const FRotator& Rotation, const FVector& Size)
{
	UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(GetOwner());
	Mesh->SetStaticMesh(Shape);
	Mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Mesh->SetupAttachment(this);
	Mesh->SetRelativeTransform(FTransform(Rotation, Location, Size / 100.0)); // The engine's shapes are 100 units wide.
	Mesh->RegisterComponent();
	Mesh->CreateDynamicMaterialInstance(0, Material)->SetVectorParameterValue(TEXT("Color"), FLinearColor(Colour));
}
