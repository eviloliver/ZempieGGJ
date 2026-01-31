// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GGJHpBarWidget.generated.h"

class UProgressBar;
/**
 * 
 */
UCLASS()
class GGJ_API UGGJHpBarWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void SetHp(int32 InHP, int32 InMaxHP);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> PbHpBar = nullptr;
};
