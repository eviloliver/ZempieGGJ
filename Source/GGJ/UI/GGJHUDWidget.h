// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GGJHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UBorder;

/**
 * 
 */
UCLASS()
class GGJ_API UGGJHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetScore(int32 InScore);

	UFUNCTION(BlueprintCallable)
	void SetLife(int32 InLife);

	UFUNCTION(BlueprintCallable)
	void SetHp(int32 InHP, int32 InMaxHP);

	UFUNCTION(BlueprintCallable)
	void SetToggleMask(uint8 Mask);

protected:
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UTextBlock> TbScore = nullptr;
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UTextBlock> TbLife = nullptr;
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UProgressBar> PbHp = nullptr;

	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UBorder> BdR = nullptr;
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UBorder> BdG = nullptr;
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UBorder> BdB = nullptr;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TbToggle = nullptr;

private:
	void ApplyBit(UBorder* Border, const FLinearColor& BaseColor, bool bOn);

};
