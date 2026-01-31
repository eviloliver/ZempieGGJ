// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Utils/GGJColor.h"
#include "GGJCharacterBase.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnHpChangedDelegate, float /*CurrentHp*/);


class UPaperSpriteComponent;
class UBoxComponent;
class USphereComponent;

UCLASS()
class GGJ_API AGGJCharacterBase : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AGGJCharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	FOnHpChangedDelegate OnHpChanged;
protected:
	virtual void Die();

	virtual void ChangeColor();
public:
	virtual int32 ApplyColorDamage(EGGJTeam AttackerTeam, uint8 AttackMask, int32 BaseDamage);

	FORCEINLINE EGGJTeam GetTeam() const { return Team; }
	FORCEINLINE uint8 GetColorMask() const { return ColorMask; }
	FORCEINLINE float GetHP() const { return HP; }

	void SetColorMask(int8 InMask);
	void SetHp(float NewHp);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Collision", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual",  meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPaperSpriteComponent> Sprite;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	EGGJTeam Team = EGGJTeam::None;

	UPROPERTY(EditDefaultsOnly, Category = "Color")
	uint8 ColorMask = ToMask(EGGJColorBit::None);

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	int32 MaxHP = 12;

	UPROPERTY(VisibleInstanceOnly, Category = "Combat")
	int32 HP = 12;
	
};
