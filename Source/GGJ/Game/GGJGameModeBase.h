// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GGJGameModeBase.generated.h"

class AController;
/**
 * 
 */

UENUM(BlueprintType)
enum class EGGJMatchState : uint8
{
	WaitingToStart,
	Playing,
	GameOver,
	Victory
};

UCLASS()
class GGJ_API AGGJGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGGJGameModeBase();

	virtual void BeginPlay() override;

	void StartGame();

	void RestartRun();

	void NotifyPlayerDied(AController* Controller);

	void HandlePlayerDead();

	EGGJMatchState GetMatchState() const { return MatchState; }
	int32 GetLives() const { return Lives; }
	int32 GetScore() const { return Score; }

protected:
	void RespawnPlayer(AController* Controller);
	void SetMatchState(EGGJMatchState NewState);

private:


protected:
	UPROPERTY(EditDefaultsOnly, Category = "Rules")
	int32 InitialLives = 3;

	UPROPERTY(EditDefaultsOnly, Category = "Rules")
	float RespawnDelay = 1.0f;

	UPROPERTY(VisibleInstanceOnly, Category = "Rules")
	int32 Lives = 0;

	UPROPERTY(VisibleInstanceOnly, Category = "Rules")
	int32 Score = 0;

	UPROPERTY(VisibleInstanceOnly, Category = "Rules")
	EGGJMatchState MatchState = EGGJMatchState::WaitingToStart;

	FTimerHandle RespawnTimerHandle;
};
