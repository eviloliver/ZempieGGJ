// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GGJHpBarWidget.h"

#include "Components/ProgressBar.h"

void UGGJHpBarWidget::SetHp(int32 InHP, int32 InMaxHP)
{
	if (!PbHpBar)
	{
		return;
	}

	const float Percent = (InMaxHP > 0) ? (float)InHP / (float)InMaxHP : 0.f;
	PbHpBar->SetPercent(FMath::Clamp(Percent, 0.f, 1.f));
}
