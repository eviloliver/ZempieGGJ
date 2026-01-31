// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NonPlayable/GGJNonPlayableCharacterBase.h"

#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Game/GGJGameInstance.h"
#include "UI/GGJHpBarWidget.h"

AGGJNonPlayableCharacterBase::AGGJNonPlayableCharacterBase()
{
	HP = MaxHP;

	// HPBar
	HpBarComp = CreateDefaultSubobject<UWidgetComponent>(TEXT("HpBarComp"));
	HpBarComp->SetupAttachment(RootComponent);
	HpBarComp->SetRelativeLocation(FVector(0.f, 0.f, 40.f));

	HpBarComp->SetWidgetSpace(EWidgetSpace::Screen);
	HpBarComp->SetDrawSize(FVector2D(150.f, 15.f));
	HpBarComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HpBarComp->SetTwoSided(true);
	HpBarComp->SetPivot(FVector2D(0.5f, 0.0f));
	HpBarComp->SetTranslucentSortPriority(10);
}

void AGGJNonPlayableCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	InitHpBarWidget();
	UpdateHpBarWidget();
}

int32 AGGJNonPlayableCharacterBase::ApplyColorDamage(EGGJTeam AttackerTeam, uint8 AttackMask, int32 BaseDamage)
{
	const int32 Dealt = Super::ApplyColorDamage(AttackerTeam, AttackMask, BaseDamage);

	UpdateHpBarWidget();

	return Dealt;
}

void AGGJNonPlayableCharacterBase::InitHpBarWidget()
{
	if (!bUseHpBar || !HpBarComp)
	{
		return;
	}

	if (!HpBarWidgetClass)
	{
		return;
	}

	HpBarComp->SetWidgetClass(HpBarWidgetClass);
	HpBarComp->InitWidget();

	CachedHpBarWidget = Cast<UGGJHpBarWidget>(HpBarComp->GetUserWidgetObject());

}

void AGGJNonPlayableCharacterBase::UpdateHpBarWidget()
{
	if (!bUseHpBar)
	{
		return;
	}
	if (!CachedHpBarWidget && HpBarComp)
	{
		CachedHpBarWidget = Cast<UGGJHpBarWidget>(HpBarComp->GetUserWidgetObject());
	}

	if (CachedHpBarWidget)
	{
		CachedHpBarWidget->SetHp(HP, MaxHP);
	}
}


void AGGJNonPlayableCharacterBase::InitFromSpawnData_Implementation(const FGGJSpawnData& Data)
{
	if (Data.HPOverride > 0)
	{
		MaxHP = Data.HPOverride;
		HP = MaxHP;
	}
	UpdateHpBarWidget();
}

void AGGJNonPlayableCharacterBase::Die()
{
	if (Collision)
	{
		Collision->SetGenerateOverlapEvents(false);
		Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	UGGJGameInstance* GI = GetGameInstance<UGGJGameInstance>();
	if (GI)
	{
		GI->AddScore(Score);
	}

	Super::Die();
}