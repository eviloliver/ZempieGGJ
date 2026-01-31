// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GGJLobbyMenuWidget.generated.h"

class UTextBlock;
class UBorder;

DECLARE_MULTICAST_DELEGATE(FOnMenuStartGame);
DECLARE_MULTICAST_DELEGATE(FOnMenuHowToPlay);
DECLARE_MULTICAST_DELEGATE(FOnMenuQuit);

/**
 * 
 */

UCLASS()
class GGJ_API UGGJLobbyMenuWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void MoveSelection(int32 Delta);
	void Confirm();

	FOnMenuStartGame OnStartGame;
	FOnMenuHowToPlay OnHowToPlay;
	FOnMenuQuit OnQuit;

protected:
	virtual void NativeConstruct() override;

	void UpdateVisual();

	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UTextBlock> TxtStart = nullptr;
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UTextBlock> TxtHowTo = nullptr;
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<UTextBlock> TxtQuit = nullptr;

private:
	int32 SelectedIndex = 0;

	void SetTextSelected(UTextBlock* Text, bool bSelected);

};
