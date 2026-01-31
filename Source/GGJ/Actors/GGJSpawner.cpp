// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/GGJSpawner.h"

#include "Characters/NonPlayable/GGJNonPlayableCharacterBase.h"
#include "Data/GGJWaveDataAsset.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AGGJSpawner::AGGJSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AGGJSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (!WaveData || WaveData->Waves.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No WaveData / Waves"));
		return;
	}

	CurrentWaveIndex = 0;
	StartWave(CurrentWaveIndex);
}

// Called every frame
void AGGJSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void AGGJSpawner::StartWave(int32 WaveIndex)
{
	if (!WaveData || !WaveData->Waves.IsValidIndex(WaveIndex))
	{
		return;
	}

	bWaitingForClear = false;
	AliveEnemies.Empty();

	CurrentEntryIndex = 0;
	StartEntry(CurrentEntryIndex);

	const FGGJWave& Wave = WaveData->Waves[WaveIndex];
	UE_LOG(LogTemp, Log, TEXT("StartWave"));
}

void AGGJSpawner::StartEntry(int32 EntryIndex)
{
	const FGGJWave& Wave = WaveData->Waves[CurrentWaveIndex];
	if (!Wave.Entries.IsValidIndex(EntryIndex))
	{
		EndWaveAndAdvance();
		return;
	}

	const FGGJWaveSpawnEntry& Entry = Wave.Entries[EntryIndex];

	RemainingToSpawn = FMath::Max(0, Entry.Count);

	if (RemainingToSpawn == 0)
	{
		CurrentEntryIndex++;
		StartEntry(CurrentEntryIndex);
		return;
	}

	GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
	GetWorldTimerManager().SetTimer(
		SpawnTimerHandle,
		this,
		&AGGJSpawner::SpawnTick,
		FMath::Max(0.01f, Entry.Interval),
		true,
		0.f
	);
}

void AGGJSpawner::SpawnTick()
{
	const auto& Wave = WaveData->Waves[CurrentWaveIndex];
	if (!Wave.Entries.IsValidIndex(CurrentEntryIndex))
	{
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
		EndWaveAndAdvance();
		return;
	}

	const FGGJWaveSpawnEntry& Entry = Wave.Entries[CurrentEntryIndex];
	if (!Entry.EnemyClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("EnemyClass null"));
		RemainingToSpawn = 0;
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
		CurrentEntryIndex++;
		StartEntry(CurrentEntryIndex);
		return;
	}

	const float X = FMath::FRandRange(Entry.MinX, Entry.MaxX);
	FVector Location = GetActorLocation();
	Location.X = X;
	//Location.Y = 50.f;
	Location.Z = Entry.SpawnZ;

	FTransform SpawnTM(FRotator::ZeroRotator, Location);

	AGGJNonPlayableCharacterBase* Enemy = GetWorld()->SpawnActorDeferred<AGGJNonPlayableCharacterBase>(
		Entry.EnemyClass,
		SpawnTM,
		this,
		nullptr,
		SpawnCollisionHandling
	);

	if (Enemy)
	{
		uint8 Mask = static_cast<uint8>(FMath::RandRange(1, 7));
		Enemy->SetColorMask(Mask);

		Enemy->InitFromSpawnData(Entry.SpawnData);

		Enemy->SetMoveSpeedZ(Entry.SpawnData.MoveSpeedZ);

		Enemy->OnDestroyed.AddDynamic(this, &AGGJSpawner::HandleEnemyDestroyed);
		AliveEnemies.Add(Enemy);

		Enemy->FinishSpawning(SpawnTM);
	}

	RemainingToSpawn--;
	if (RemainingToSpawn <= 0)
	{
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
		CurrentEntryIndex++;
		StartEntry(CurrentEntryIndex);
	}
}

void AGGJSpawner::EndWaveAndAdvance()
{
	const auto& Wave = WaveData->Waves[CurrentWaveIndex];

	UE_LOG(LogTemp, Log, TEXT("EndWave"));

	if (Wave.bWaitUntilCleared)
	{
		if (AliveEnemies.Num() > 0)
		{
			bWaitingForClear = true;
			return;
		}
	}

	const float Delay = FMath::Max(0.f, Wave.DelayAfterWave);

	GetWorldTimerManager().SetTimer(
		NextWaveTimerHandle,
		this,
		&AGGJSpawner::AdvanceToNextWave,
		Delay,
		false
	);
}

void AGGJSpawner::AdvanceToNextWave()
{
	CurrentWaveIndex++;

	if (!WaveData->Waves.IsValidIndex(CurrentWaveIndex))
	{
		if (WaveData->bLoop && WaveData->Waves.Num() > 0)
		{
			CurrentWaveIndex = 0;
		}
		else
		{
			UE_LOG(LogTemp, Log, TEXT("[WaveSpawner] All waves finished"));
			UGameplayStatics::OpenLevel(this, FName(TEXT("GameOver")));
		}
	}

	StartWave(CurrentWaveIndex);
}

void AGGJSpawner::HandleEnemyDestroyed(AActor* DestroyedActor)
{
	AliveEnemies.Remove(DestroyedActor);

	if (bWaitingForClear && AliveEnemies.Num() == 0)
	{
		bWaitingForClear = false;
		AdvanceToNextWave();
	}
}
