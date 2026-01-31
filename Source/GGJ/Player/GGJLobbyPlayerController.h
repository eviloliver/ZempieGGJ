// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GGJLobbyPlayerController.generated.h"

/**
 * 
 */
class UGGJLobbyMenuWidget;
class UInputMappingContext;
class UInputAction;

UCLASS()
class GGJ_API AGGJLobbyPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGGJLobbyMenuWidget> LobbyWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> LobbyInputMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MenuUpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MenuDownAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MenuConfirmAction;

private:
	UPROPERTY()
	TObjectPtr<UGGJLobbyMenuWidget> LobbyWidget;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> HowToWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> HowToWidget = nullptr;

	void OnMenuUp();
	void OnMenuDown();
	void OnMenuConfirm();

	void StartGame();
	void CloseHowTo();
	void OpenHowTo();
	void QuitGame();

	bool bHowToOpen = false;


};
