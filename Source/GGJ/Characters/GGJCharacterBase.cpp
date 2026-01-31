// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/GGJCharacterBase.h"

// #include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Paper2D/Classes/PaperSpriteComponent.h"

// Sets default values
AGGJCharacterBase::AGGJCharacterBase()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	SetRootComponent(Collision);

	Collision->SetSphereRadius(20.f);
	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Collision->SetCollisionObjectType(ECC_Pawn);
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	Collision->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	Collision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Collision->SetGenerateOverlapEvents(true);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(RootComponent);

	Sprite->SetRelativeLocation(FVector(0.f, 0.f, 0.f));

}

// Called when the game starts or when spawned
void AGGJCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	ChangeColor();
}

// Called every frame
void AGGJCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AGGJCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AGGJCharacterBase::Die()
{
	Destroy();
}

void AGGJCharacterBase::ChangeColor()
{
	if (Sprite)
	{
		Sprite->SetSpriteColor(ColorFromMask(ColorMask));
	}
}

int32 AGGJCharacterBase::ApplyColorDamage(EGGJTeam AttackerTeam, uint8 AttackMask, int32 BaseDamage)
{
	if (AttackerTeam == Team)
	{
		return 0;
	}

	const int32 FinalDamage = GGJCalcColorDamage(AttackMask, ColorMask, BaseDamage);
	if (FinalDamage <= 0)
	{
		return 0;
	}

	HP = FMath::Max(0, HP - FinalDamage);

	if (HP <= 0)
	{
		Die();
	}

	return FinalDamage;
}

void AGGJCharacterBase::SetColorMask(int8 InMask)
{
	ColorMask = (InMask & 0x7);
	ChangeColor();
}

void AGGJCharacterBase::SetHp(float NewHp)
{
	HP = FMath::Clamp<float>(NewHp, 0.0f, MaxHP);

	OnHpChanged.Broadcast(HP);
}
