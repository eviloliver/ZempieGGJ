// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GGJColor.generated.h"

UENUM(BlueprintType)
enum class EGGJTeam : uint8
{
	None,
	Player,
	Enemy
};

UENUM(BlueprintType)
enum class EGGJColorBit : uint8
{
	None = 0,
	R = 1 << 0,
	G = 1 << 1,
	B = 1 << 2,
};

FORCEINLINE uint8 ToMask(EGGJColorBit Bit)
{
	return static_cast<uint8>(Bit);
}

FORCEINLINE FLinearColor ColorFromMask(uint8 Mask)
{
	const float R = (Mask & ToMask(EGGJColorBit::R)) ? 0.8f : 0.f;
	const float G = (Mask & ToMask(EGGJColorBit::G)) ? 0.8f : 0.f;
	const float B = (Mask & ToMask(EGGJColorBit::B)) ? 0.8f : 0.f;
	return FLinearColor(R, G, B, 1.f);
}

FORCEINLINE bool IsValidMask(uint8 Mask)
{
	return (Mask & 0x7) != 0;
}

FORCEINLINE int32 GGJCountChannelMatches(uint8 A, uint8 B)
{
	const uint8 Diff = (A ^ B) & 0x7;
	const int32 DiffCount =
		((Diff >> 0) & 1) +
		((Diff >> 1) & 1) +
		((Diff >> 2) & 1);

	return 3 - DiffCount;
}

FORCEINLINE int32 GGJCalcColorDamage(uint8 AttackMask, uint8 TargetMask, int32 BaseDamage = 4)
{
	const int32 Matches = GGJCountChannelMatches(AttackMask, TargetMask);

	switch (Matches)
	{
	case 3: 
		return BaseDamage;    
	case 2: 
		return BaseDamage / 2;
	case 1: 
		return BaseDamage / 4;
	default: 
		return 0;            
	}
}
FORCEINLINE bool HasColorBit(uint8 Mask, EGGJColorBit Bit)
{
	return (Mask & ToMask(Bit)) != 0;
}
FORCEINLINE uint8 NormalizeMask(uint8 Mask)
{
	return Mask & 0x7;
}