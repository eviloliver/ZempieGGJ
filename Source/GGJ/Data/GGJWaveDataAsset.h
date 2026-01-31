// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GGJWaveDataAsset.generated.h"

/**
 * 
 */

class AGGJCharacterBase;

USTRUCT(BlueprintType)
struct FGGJSpawnData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveSpeedZ = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FireInterval = 1.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 HPOverride = -1;
};

USTRUCT(BlueprintType)
struct FGGJWaveSpawnEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AGGJCharacterBase> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Count = 5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Interval = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinX = -600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxX = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawnZ = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0", ClampMax = "7"))
	int32 FixedColorMask = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGGJSpawnData SpawnData;
};

USTRUCT(BlueprintType)
struct FGGJWave
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName WaveName = "Wave";

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGGJWaveSpawnEntry> Entries;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DelayAfterWave = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bWaitUntilCleared = false;
};

UCLASS()
class GGJ_API UGGJWaveDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGGJWave> Waves;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bLoop = false;
};
