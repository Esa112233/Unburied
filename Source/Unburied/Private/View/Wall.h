#pragma once

#include "GameFramework/Actor.h"
#include "Wall.generated.h"

class UMaterialInstanceDynamic;

/** A solid block that nobody can climb, if it is at least 40 cm high. It turns see-through when it hides the player's character. */
UCLASS()
class AWall : public AActor
{
	GENERATED_BODY()

public:
	AWall();

	/** Sets the full width, depth and height, in Unreal units. The actor's location is the middle. */
	void SetSize(const FVector& Size);

	/** Called by the camera each frame. Moves smoothly towards see-through or solid. */
	void UpdateFade(bool bInTheWay, float DeltaTime);

	/** 1 is solid. */
	float GetOpacity() const { return Opacity; }

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> SolidMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> FadedMaterial;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> Solid;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> Faded;

	float Opacity = 1.0f;
};
