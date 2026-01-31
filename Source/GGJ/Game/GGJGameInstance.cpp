// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GGJGameInstance.h"

void UGGJGameInstance::StartNewRun(int32 InLives)
{
	Lives = InLives;
	Score = 0;
	bRunInitialized = true;
	OnLivesChanged.Broadcast(Lives);
	OnScoreChanged.Broadcast(Score);
}

int32 UGGJGameInstance::ConsumeLife()
{
	Lives = FMath::Max(0, Lives - 1);
	OnLivesChanged.Broadcast(Lives);
	return Lives;
}

void UGGJGameInstance::ResetRun()
{
	Lives = 0;
	bRunInitialized = false;
}

void UGGJGameInstance::AddScore(int32 Delta)
{
	Score += Delta;
	Score = FMath::Max(0, Score);
	UE_LOG(LogTemp, Warning, TEXT("%d -> Score"), Score);
	OnScoreChanged.Broadcast(Score);
}
