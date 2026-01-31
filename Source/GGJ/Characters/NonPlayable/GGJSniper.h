// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/NonPlayable/GGJNonPlayableCharacterBase.h"
#include "GGJSniper.generated.h"

class AGGJProjectile;
/**
 * 
 */
UCLASS()
class GGJ_API AGGJSniper : public AGGJNonPlayableCharacterBase
{
	GENERATED_BODY()
	
	AGGJSniper();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	void UpdateMovement(float DeltaSeconds);
	void StartFiring();
	void FireOnce();

private:

	// Fire
	UPROPERTY(EditAnywhere, Category = "AI|Fire")
	float FireInterval = 3.f;

	UPROPERTY(EditAnywhere, Category = "AI|Fire")
	TSubclassOf<AGGJProjectile> ProjectileClass;

	FTimerHandle FireTimer;

	float SpawnTime = 0.f;
	FVector SpawnLocation = FVector::ZeroVector;
};
