// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GGJGameOverWidget.generated.h"

class UTextBlock;

/**
 * 
 */
UCLASS()
class GGJ_API UGGJGameOverWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void SetScore(int32 InScore);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TxtScore = nullptr;
};
