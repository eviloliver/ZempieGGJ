// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/NonPlayable/GGJNonPlayableCharacterBase.h"
#include "GGJNomad.generated.h"

/**
 * 
 */

class AGGJProjectile;

UENUM(BlueprintType)
enum class EGGJEnemyMovePattern : uint8
{
	StraightDown,
	SineDown,
};

UCLASS()
class GGJ_API AGGJNomad : public AGGJNonPlayableCharacterBase
{
	GENERATED_BODY()
	
public:
	AGGJNomad();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void UpdateMovement(float DeltaSeconds);
	void StartFiring();
	void FireOnce();

private:
	UPROPERTY(EditAnywhere, Category = "AI|Move")
	EGGJEnemyMovePattern MovePattern = EGGJEnemyMovePattern::StraightDown;



	// Fire
	UPROPERTY(EditAnywhere, Category = "AI|Fire")
	float FireInterval = 0.f;

	UPROPERTY(EditAnywhere, Category = "AI|Fire")
	TSubclassOf<AGGJProjectile> ProjectileClass;

	FTimerHandle FireTimer;

	float SpawnTime = 0.f;
	FVector SpawnLocation = FVector::ZeroVector;
};
