// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/GGJPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "Camera/CameraActor.h"
#include "Characters/Playable/GGJPlayerCharacter.h"
#include "Game/GGJGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UI/GGJHUDWidget.h"

AGGJPlayerController::AGGJPlayerController()
{
}

void AGGJPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		return;
	}
	if (HUDClass)
	{
		HUD = CreateWidget<UGGJHUDWidget>(this, HUDClass);
		if (HUD)
		{
			HUD->AddToViewport(0);
		}
	}

	BindToGameInstance();

	BindToPawn(GetPawn());
}

void AGGJPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	TArray<AActor*> FoundCameras;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName("MainCamera"), FoundCameras);

	if (!FoundCameras.IsEmpty())
	{
		SetViewTarget(FoundCameras[0]);
	}
	BindToPawn(InPawn);

}

void AGGJPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>())
	{
		if (LivesHandle.IsValid())
		{
			GI->OnLivesChanged.Remove(LivesHandle);
		}
		if (ScoreHandle.IsValid())
		{
			GI->OnScoreChanged.Remove(ScoreHandle);
		}
	}
	Super::EndPlay(EndPlayReason);

}

void AGGJPlayerController::BindToGameInstance()
{

	if (!HUD)
	{
		return;
	}

	if (UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>())
	{
		if (LivesHandle.IsValid())
		{
			GI->OnLivesChanged.Remove(LivesHandle);
		}
		if (ScoreHandle.IsValid())
		{
			GI->OnScoreChanged.Remove(ScoreHandle);
		}

		HUD->SetLife(GI->Lives);
		HUD->SetScore(GI->Score);

		LivesHandle = GI->OnLivesChanged.AddUObject(this, &AGGJPlayerController::HandleLivesChanged);
		ScoreHandle = GI->OnScoreChanged.AddUObject(this, &AGGJPlayerController::HandleScoreChanged);
	}
}

void AGGJPlayerController::BindToPawn(APawn* InPawn)
{
	if (!HUD)
	{
		return;
	}
	AGGJPlayerCharacter* P = Cast<AGGJPlayerCharacter>(InPawn);
	if (!P)
	{
		return;
	}
	HUD->SetHp(P->GetHP(), P->GetMaxHP());
	HUD->SetToggleMask(P->GetColorMask());

	P->OnHpChanged.AddLambda([this](int32 Hp, int32 MaxHp) { if (HUD) HUD->SetHp(Hp, MaxHp); });
	P->OnToggleChanged.AddLambda([this](uint8 Mask) { if (HUD) HUD->SetToggleMask(Mask); });

}

void AGGJPlayerController::HandleLivesChanged(int32 NewLives)
{
	if (HUD)
	{
		HUD->SetLife(NewLives);
	}
}

void AGGJPlayerController::HandleScoreChanged(int32 NewScore)
{
	if (HUD)
	{
		HUD->SetScore(NewScore);
	}
}
