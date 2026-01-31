// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/GGJCharacterBase.h"
#include "Utils/GGJColor.h"
#include "GGJPlayerCharacter.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnHpChanged, int32 /*HP*/, int32 /*MaxHP*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnToggleChanged, uint8 /*Mask*/);

struct FInputActionValue;
class UInputMappingContext;
class UInputAction;

/**
 * 
 */
UCLASS()
class GGJ_API AGGJPlayerCharacter : public AGGJCharacterBase
{
	GENERATED_BODY()
	
public:
	virtual void PawnClientRestart() override;

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	virtual int32 ApplyColorDamage(EGGJTeam AttackerTeam, uint8 AttackMask, int32 BaseDamage) override;

	FORCEINLINE void SetIsDead(bool IsDead) { bIsDead = IsDead;	}

public:
	FOnHpChanged OnHpChanged;
	FOnToggleChanged OnToggleChanged;

	int32 GetMaxHP() const { return MaxHP; }

protected:
	virtual void Die() override;
private:
	UFUNCTION()
	void HandleMoveInput(const FInputActionValue& InputActionValue);

	UFUNCTION()
	void HandleFireStarted();

	UFUNCTION()
	void HandleFireCompleted();

	void FireOnce();

	UFUNCTION()
	void HandleToggleRInput();

	UFUNCTION()
	void HandleToggleGInput();

	UFUNCTION()
	void HandleToggleBInput();

	void ToggleColor(EGGJColorBit ColorBit);
	

private:
	UPROPERTY(EditAnywhere, Category = "Move")
	float MoveSpeed = 200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AActor> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	float FireInterval = 0.2f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	bool bHoldToAutoFire = true;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	FVector MuzzleOffset = FVector(0.f, 0.f, 0.f);

	FTimerHandle FireTimerHandle;

	// Dead
	bool bIsDead = false;

	// Input Actions
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ToggleRAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ToggleGAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ToggleBAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> InputMappingContext;
};
