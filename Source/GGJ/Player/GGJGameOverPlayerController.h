// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GGJGameOverPlayerController.generated.h"

class UInputMappingContext;
class UGGJGameOverWidget;
class UInputAction;
/**
 * 
 */
UCLASS()
class GGJ_API AGGJGameOverPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGGJGameOverWidget> GameOverWidgetClass;

	UPROPERTY()
	TObjectPtr<UGGJGameOverWidget> GameOverWidget = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> GameOverInputMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ToTitleAction;

	UFUNCTION()
	void ToTitle();

};
