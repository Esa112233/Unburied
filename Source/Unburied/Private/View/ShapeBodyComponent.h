#pragma once

#include "Components/SceneComponent.h"
#include "ShapeBodyComponent.generated.h"

class UStaticMesh;

/** Draws a character with basic shapes until there is real art. A long beak shows its front. */
UCLASS()
class UShapeBodyComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UShapeBodyComponent();

	/** Call once, when play begins. The sizes are those of the character's collision capsule. */
	void Build(const FColor& Colour, float Radius, float HalfHeight);

private:
	void AddShape(UStaticMesh* Shape, const FColor& Colour, const FVector& Location, const FRotator& Rotation, const FVector& Size);

	UPROPERTY()
	TObjectPtr<UStaticMesh> Cylinder;

	UPROPERTY()
	TObjectPtr<UStaticMesh> Sphere;

	UPROPERTY()
	TObjectPtr<UStaticMesh> Cone;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> Material;
};
