// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GGJLobbyMenuWidget.h"

#include "Components/Border.h"
#include "Components/TextBlock.h"

void UGGJLobbyMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SelectedIndex = 0;
	UpdateVisual();
}


void UGGJLobbyMenuWidget::SetTextSelected(UTextBlock* Text, bool bSelected)
{
	if (!Text)
	{
		return;
	}
	Text->SetColorAndOpacity(bSelected ? FLinearColor(1, 1, 1, 1) : FLinearColor(0.6f, 0.6f, 0.6f, 1));
	
}

void UGGJLobbyMenuWidget::UpdateVisual()
{
	SetTextSelected(TxtStart, SelectedIndex == 0);
	SetTextSelected(TxtHowTo, SelectedIndex == 1);
	SetTextSelected(TxtQuit, SelectedIndex == 2);
}

void UGGJLobbyMenuWidget::MoveSelection(int32 Delta)
{
	SelectedIndex = (SelectedIndex + Delta) % 3;
	if (SelectedIndex < 0)
	{
		SelectedIndex += 3;
	}
	UpdateVisual();
}

void UGGJLobbyMenuWidget::Confirm()
{
	switch (SelectedIndex)
	{
	case 0: 
		OnStartGame.Broadcast(); break;
	case 1: 
		OnHowToPlay.Broadcast(); break;
	case 2: 
		OnQuit.Broadcast(); break;
	}
}