// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Delegates/Delegate.h"
#include "GGJPlayerController.generated.h"

class UGGJGameInstance;
class UGGJHUDWidget;
/**
 * 
 */
UCLASS()
class GGJ_API AGGJPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AGGJPlayerController();

	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


	FDelegateHandle LivesHandle;
	FDelegateHandle ScoreHandle;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGGJHUDWidget> HUDClass;

	UPROPERTY()
	TObjectPtr<UGGJHUDWidget> HUD;

private:
	void BindToGameInstance();
	void BindToPawn(APawn* InPawn);

	void HandleLivesChanged(int32 NewLives);
	void HandleScoreChanged(int32 NewScore);

};
