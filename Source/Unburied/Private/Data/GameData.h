#pragma once

#include "CoreMinimal.h"
#include "GameData.generated.h"

// The contents of Content/Data. To add a number, add it here and to the file: loading fails
// if the two do not match. Distances are in metres, times in seconds, damage and health in
// health points, and shares from 0 to 1. Unreal measures distance in centimetres.

USTRUCT()
struct FPlayerMoveData
{
	GENERATED_BODY()

	UPROPERTY()
	float Speed = 0.0f;

	UPROPERTY()
	float TimeToFullSpeed = 0.0f;
};

USTRUCT()
struct FPlayerAttackHitData
{
	GENERATED_BODY()

	UPROPERTY()
	float Damage = 0.0f;
};

USTRUCT()
struct FPlayerAttackData
{
	GENERATED_BODY()

	UPROPERTY()
	float Range = 0.0f;

	UPROPERTY()
	float ComboResetTime = 0.0f;

	UPROPERTY()
	TArray<FPlayerAttackHitData> Hits;
};

USTRUCT()
struct FPlayerSpecialData
{
	GENERATED_BODY()

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	float Range = 0.0f;

	UPROPERTY()
	float Windup = 0.0f;
};

USTRUCT()
struct FPlayerDriftData
{
	GENERATED_BODY()

	UPROPERTY()
	float Distance = 0.0f;

	UPROPERTY()
	float Duration = 0.0f;

	UPROPERTY()
	int32 Charges = 0;

	UPROPERTY()
	float RechargeTime = 0.0f;
};

USTRUCT()
struct FPlayerCastData
{
	GENERATED_BODY()

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	float Speed = 0.0f;

	UPROPERTY()
	int32 Charges = 0;
};

/** Player.json */
USTRUCT()
struct FPlayerData
{
	GENERATED_BODY()

	UPROPERTY()
	float MaxHealth = 0.0f;

	/** How long an early press is remembered. */
	UPROPERTY()
	float InputBufferTime = 0.0f;

	/** Added share of Attack and Special damage at 1 health. */
	UPROPERTY()
	float NearDeathDamageBonus = 0.0f;

	UPROPERTY()
	FPlayerMoveData Move;

	UPROPERTY()
	FPlayerAttackData Attack;

	UPROPERTY()
	FPlayerSpecialData Special;

	UPROPERTY()
	FPlayerDriftData Drift;

	UPROPERTY()
	FPlayerCastData Cast;
};

USTRUCT()
struct FSoldierData
{
	GENERATED_BODY()

	UPROPERTY()
	float MaxHealth = 0.0f;

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	float Windup = 0.0f;

	/** Width of the shielded front, in degrees. */
	UPROPERTY()
	float BlockAngle = 0.0f;
};

USTRUCT()
struct FCrawlerData
{
	GENERATED_BODY()

	UPROPERTY()
	float MaxHealth = 0.0f;

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	int32 GroupMin = 0;

	UPROPERTY()
	int32 GroupMax = 0;

	UPROPERTY()
	float HearingRange = 0.0f;
};

USTRUCT()
struct FTendrilData
{
	GENERATED_BODY()

	UPROPERTY()
	float MaxHealth = 0.0f;

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	float Windup = 0.0f;

	UPROPERTY()
	float Reach = 0.0f;

	UPROPERTY()
	float PullDistance = 0.0f;
};

/** Enemies.json */
USTRUCT()
struct FEnemiesData
{
	GENERATED_BODY()

	/** How many enemies may wind up at the same time. */
	UPROPERTY()
	int32 MaxWindingUp = 0;

	UPROPERTY()
	FSoldierData Soldier;

	UPROPERTY()
	FCrawlerData Crawler;

	UPROPERTY()
	FTendrilData Tendril;
};

USTRUCT()
struct FSpikeTrapData
{
	GENERATED_BODY()

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	float ArmTime = 0.0f;

	UPROPERTY()
	float RearmTime = 0.0f;
};

USTRUCT()
struct FRewardsData
{
	GENERATED_BODY()

	UPROPERTY()
	float Heal = 0.0f;

	/** Added share of damage for each reward taken. */
	UPROPERTY()
	float DamageBonus = 0.0f;
};

/** Rooms.json */
USTRUCT()
struct FRoomsData
{
	GENERATED_BODY()

	UPROPERTY()
	int32 EncountersPerClimb = 0;

	UPROPERTY()
	float SpawnWarningTime = 0.0f;

	/** Closest an enemy may appear to Morrow. */
	UPROPERTY()
	float MinSpawnDistance = 0.0f;

	UPROPERTY()
	int32 EnemiesLeftForNextWave = 0;

	UPROPERTY()
	FSpikeTrapData SpikeTrap;

	UPROPERTY()
	FRewardsData Rewards;
};

USTRUCT()
struct FCleanCutData
{
	GENERATED_BODY()

	UPROPERTY()
	float FirstHitDamage = 0.0f;

	UPROPERTY()
	float LaterHitDamage = 0.0f;
};

USTRUCT()
struct FRaggedData
{
	GENERATED_BODY()

	UPROPERTY()
	float MaxHealth = 0.0f;

	/** Health points. */
	UPROPERTY()
	float KillHeal = 0.0f;

	/** Share of maximum health. */
	UPROPERTY()
	float KillHealBelow = 0.0f;
};

USTRUCT()
struct FBrokenBoneData
{
	GENERATED_BODY()

	UPROPERTY()
	float TrapDamageToMorrow = 0.0f;

	UPROPERTY()
	float TrapDamageToEnemies = 0.0f;

	UPROPERTY()
	float DriftRechargeTime = 0.0f;
};

/** Scars.json. Values multiply the normal number, except where noted. */
USTRUCT()
struct FScarsData
{
	GENERATED_BODY()

	UPROPERTY()
	FCleanCutData CleanCut;

	UPROPERTY()
	FRaggedData Ragged;

	UPROPERTY()
	FBrokenBoneData BrokenBone;
};

USTRUCT()
struct FTenantComboData
{
	GENERATED_BODY()

	UPROPERTY()
	int32 Hits = 0;

	/** For each hit. */
	UPROPERTY()
	float Damage = 0.0f;
};

USTRUCT()
struct FTenantMoveData
{
	GENERATED_BODY()

	UPROPERTY()
	float Damage = 0.0f;
};

USTRUCT()
struct FTenantDrainData
{
	GENERATED_BODY()

	UPROPERTY()
	float Damage = 0.0f;

	UPROPERTY()
	float Interval = 0.0f;

	UPROPERTY()
	float StopsAtHealth = 0.0f;
};

USTRUCT()
struct FTenantCounterData
{
	GENERATED_BODY()

	/** Attacks in a row that set it off. */
	UPROPERTY()
	int32 AttacksTaken = 0;

	UPROPERTY()
	float StepBackDistance = 0.0f;

	UPROPERTY()
	float Damage = 0.0f;
};

/** Tenant.json */
USTRUCT()
struct FTenantData
{
	GENERATED_BODY()

	UPROPERTY()
	float MaxHealth = 0.0f;

	/** Share of maximum health. */
	UPROPERTY()
	float PhaseTwoBelow = 0.0f;

	UPROPERTY()
	FTenantComboData Combo;

	UPROPERTY()
	FTenantMoveData Leap;

	UPROPERTY()
	FTenantMoveData Sweep;

	UPROPERTY()
	FTenantDrainData Drain;

	/** By weapon id. */
	UPROPERTY()
	TMap<FName, FTenantCounterData> Counters;
};

USTRUCT()
struct FCameraData
{
	GENERATED_BODY()

	/** Degrees below level. */
	UPROPERTY()
	float AngleDown = 0.0f;

	/** Degrees around, as seen from above. */
	UPROPERTY()
	float Turn = 0.0f;

	UPROPERTY()
	float Distance = 0.0f;

	/** Width of the view, in degrees. */
	UPROPERTY()
	float FieldOfView = 0.0f;

	/** How far the camera trails behind Morrow. 0 is not at all. */
	UPROPERTY()
	float FollowTime = 0.0f;
};

USTRUCT()
struct FWallFadeData
{
	GENERATED_BODY()

	/** Of a wall that hides Morrow. 1 is solid. */
	UPROPERTY()
	float Opacity = 0.0f;

	UPROPERTY()
	float Time = 0.0f;
};

USTRUCT()
struct FColoursData
{
	GENERATED_BODY()

	UPROPERTY()
	FColor Morrow = FColor(ForceInit);

	UPROPERTY()
	FColor Soldier = FColor(ForceInit);

	UPROPERTY()
	FColor Crawler = FColor(ForceInit);

	UPROPERTY()
	FColor Tendril = FColor(ForceInit);

	UPROPERTY()
	FColor Tenant = FColor(ForceInit);

	/** The beak that shows which way a character faces. */
	UPROPERTY()
	FColor Front = FColor(ForceInit);

	UPROPERTY()
	FColor Wall = FColor(ForceInit);
};

/** View.json. Changes how the game looks, never what happens in it. */
USTRUCT()
struct FViewData
{
	GENERATED_BODY()

	UPROPERTY()
	FCameraData Camera;

	UPROPERTY()
	FWallFadeData WallFade;

	UPROPERTY()
	FColoursData Colours;
};

/** Every game number. Each field is read from the file of the same name, such as Player.json. */
USTRUCT()
struct FGameData
{
	GENERATED_BODY()

	UPROPERTY()
	FPlayerData Player;

	UPROPERTY()
	FEnemiesData Enemies;

	UPROPERTY()
	FRoomsData Rooms;

	UPROPERTY()
	FScarsData Scars;

	UPROPERTY()
	FTenantData Tenant;

	UPROPERTY()
	FViewData View;
};

/**
 * Reads every file in this folder and checks every field. Returns one message for each
 * problem, naming the file and the field, and leaves OutData alone if there are any.
 */
TArray<FString> LoadGameData(const FString& Folder, FGameData& OutData);
