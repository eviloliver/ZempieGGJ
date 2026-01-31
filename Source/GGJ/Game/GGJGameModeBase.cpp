// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/GGJGameModeBase.h"

#include "GGJGameInstance.h"
#include "Actors/GGJSpawner.h"
#include "Kismet/GameplayStatics.h"

AGGJGameModeBase::AGGJGameModeBase()
{
}

void AGGJGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	if (UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>())
	{
		if (!GI->bRunInitialized)
		{
			GI->StartNewRun(InitialLives);
		}
	}
	StartGame();
}

void AGGJGameModeBase::StartGame()
{
	SetMatchState(EGGJMatchState::Playing);

}

void AGGJGameModeBase::NotifyPlayerDied(AController* Controller)
{
	/*if (!Controller)
	{
		return;
	}

	Lives--;

	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGGJSpawner::StaticClass(), Found);
	if (Found.Num() > 0)
	{
		if (AGGJSpawner* Spawner = Cast<AGGJSpawner>(Found[0]))
		{
			Spawner->RestartCurrentWave(true);
		}
	}

	if (Lives > 0)
	{
		RespawnPlayer(Controller);
	}
	else
	{
		SetMatchState(EGGJMatchState::GameOver);
	}*/
}

void AGGJGameModeBase::HandlePlayerDead()
{
	UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>();
	if (!GI)
	{
		UGameplayStatics::OpenLevel(this, FName(*GetWorld()->GetName()));
		return;
	}

	const int32 Remaining = GI->ConsumeLife();

	if (Remaining > 0)
	{
		UGameplayStatics::OpenLevel(this, FName(*GetWorld()->GetName()));
	}
	else
	{
		UGameplayStatics::OpenLevel(this, FName(TEXT("GameOver")));
	}
}

void AGGJGameModeBase::RespawnPlayer(AController* Controller)
{
	if (!Controller)
	{
		return;
	}

	RestartPlayer(Controller);
}

void AGGJGameModeBase::SetMatchState(EGGJMatchState NewState)
{	
	MatchState = NewState;
}

void AGGJGameModeBase::RestartRun()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	const FName LevelName = FName(*World->GetName());
	UGameplayStatics::OpenLevel(World, LevelName);
}
