// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GGJSpawner.generated.h"


class UGGJWaveDataAsset;

UCLASS()
class GGJ_API AGGJSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGGJSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	void StartWave(int32 WaveIndex);
	void StartEntry(int32 EntryIndex);
	void SpawnTick();
	void EndWaveAndAdvance();
	void AdvanceToNextWave();

	UFUNCTION()
	void HandleEnemyDestroyed(AActor* DestroyedActor);

private:
	UPROPERTY(EditAnywhere, Category = "Wave")
	TObjectPtr<UGGJWaveDataAsset> WaveData;

	UPROPERTY(EditAnywhere, Category = "Spawn")
	ESpawnActorCollisionHandlingMethod SpawnCollisionHandling = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	FTimerHandle SpawnTimerHandle;
	FTimerHandle NextWaveTimerHandle;

	int32 CurrentWaveIndex = 0;
	int32 CurrentEntryIndex = 0;
	int32 RemainingToSpawn = 0;

	// bWaitUntilCleared¿ë
	UPROPERTY()
	TSet<TObjectPtr<AActor>> AliveEnemies;
	bool bWaitingForClear = false;
};
