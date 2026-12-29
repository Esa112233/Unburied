#include "Player/Morrow.h"

#include "Components/CapsuleComponent.h"
#include "Data/GameDataSubsystem.h"
#include "Player/PlayerCommandComponent.h"
#include "View/ShapeBodyComponent.h"

AMorrow::AMorrow()
{
	bUseControllerRotationYaw = false;
	Commands = CreateDefaultSubobject<UPlayerCommandComponent>(TEXT("Commands"));
	Body = CreateDefaultSubobject<UShapeBodyComponent>(TEXT("Body"));
	Body->SetupAttachment(GetCapsuleComponent());
}

void AMorrow::BeginPlay()
{
	Super::BeginPlay();
	Body->Build(UGameDataSubsystem::Get(this).View.Colours.Morrow, GetCapsuleComponent()->GetScaledCapsuleRadius(), GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
}
