// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GGJHUDWidget.h"

#include "Components/Border.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Utils/GGJColor.h"

void UGGJHUDWidget::SetScore(int32 InScore)
{
	if (TbScore)
	{
		TbScore->SetText(FText::AsNumber(InScore));
	}
}

void UGGJHUDWidget::SetLife(int32 InLife)
{
	if (TbLife)
	{
		TbLife->SetText(FText::AsNumber(InLife));
	}
}

void UGGJHUDWidget::SetHp(int32 InHP, int32 InMaxHP)
{
	if (!PbHp)
	{
		return;
	}
	const float Pct = (InMaxHP > 0) ? (float)InHP / (float)InMaxHP : 0.f;
	PbHp->SetPercent(FMath::Clamp(Pct, 0.f, 1.f));
}

void UGGJHUDWidget::SetToggleMask(uint8 Mask)
{
	ApplyBit(BdR, FLinearColor(1, 0, 0, 1), HasColorBit(Mask, EGGJColorBit::R));
	ApplyBit(BdG, FLinearColor(0, 1, 0, 1), HasColorBit(Mask, EGGJColorBit::G));
	ApplyBit(BdB, FLinearColor(0, 0, 1, 1), HasColorBit(Mask, EGGJColorBit::B));

	if (TbToggle)
	{
		TbToggle->SetText(FText::FromString(FString::Printf(TEXT("Mask: %d"), (int32)Mask)));
	}
}

void UGGJHUDWidget::ApplyBit(UBorder* Border, const FLinearColor& BaseColor, bool bOn)
{
	if (!Border) return;

	if (bOn)
	{
		Border->SetBrushColor(FLinearColor(BaseColor.R, BaseColor.G, BaseColor.B, 1.f));
	}
	else
	{
		const float Dim = 0.25f;
		const float Alpha = 0.45f;
		Border->SetBrushColor(FLinearColor(BaseColor.R * Dim, BaseColor.G * Dim, BaseColor.B * Dim, Alpha));
	}
}
