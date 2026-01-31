// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GGJGameInstance.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnIntChanged, int32);

/**
 * 
 */
UCLASS()
class GGJ_API UGGJGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void StartNewRun(int32 InLives);

	UFUNCTION()
	int32 ConsumeLife();

	UFUNCTION()
	void ResetRun();

	UFUNCTION()
	void AddScore(int32 Delta);

	FOnIntChanged OnLivesChanged;
	FOnIntChanged OnScoreChanged;
public:
	UPROPERTY(BlueprintReadOnly)
	int32 Lives = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 Score = 0;

	UPROPERTY(BlueprintReadOnly)
	bool bRunInitialized = false;
	
};
