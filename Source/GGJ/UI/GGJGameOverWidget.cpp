// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GGJGameOverWidget.h"

#include "Components/TextBlock.h"

void UGGJGameOverWidget::SetScore(int32 InScore)
{
	if (TxtScore)
	{
		TxtScore->SetText(FText::AsNumber(InScore));
	}
}
