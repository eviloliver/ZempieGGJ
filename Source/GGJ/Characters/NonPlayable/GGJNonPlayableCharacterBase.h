// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/GGJCharacterBase.h"
#include "Data/GGJWaveDataAsset.h"
#include "GGJNonPlayableCharacterBase.generated.h"

class UWidgetComponent;
class UGGJWidgetComponent;
class UGGJHpBarWidget;
class UGGJUserWidget;
/**
 * 
 */
UCLASS()
class GGJ_API AGGJNonPlayableCharacterBase : public AGGJCharacterBase
{
	GENERATED_BODY()

public:
	AGGJNonPlayableCharacterBase();

	virtual void PostInitializeComponents() override;

	virtual int32 ApplyColorDamage(EGGJTeam AttackerTeam, uint8 AttackMask, int32 BaseDamage) override; 
protected:
	void InitHpBarWidget();
	void UpdateHpBarWidget();

protected:
	UPROPERTY(VisibleAnywhere, Category = "UI")
	TObjectPtr<UWidgetComponent> HpBarComp = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UGGJHpBarWidget> HpBarWidgetClass;

	UPROPERTY()
	TObjectPtr<UGGJHpBarWidget> CachedHpBarWidget = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	bool bUseHpBar = true;

public:
	UFUNCTION(BlueprintNativeEvent)
	void InitFromSpawnData(const FGGJSpawnData& Data);

	virtual void Die() override;

	FORCEINLINE void SetMoveSpeedZ(float InSpeed) { MoveSpeedZ = InSpeed; }
	FORCEINLINE void SetSineAmplitudeX(float InSineAmplitudeX) { SineAmplitudeX = InSineAmplitudeX; }
	FORCEINLINE void SetSineFrequency(float InSineFrequency) { SineFrequency = InSineFrequency; }
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Score")
	float Score = 10.f;

	UPROPERTY(EditAnywhere, Category = "AI|Move")
	float MoveSpeedZ = 200.f;

	UPROPERTY(EditAnywhere, Category = "AI|Move")
	float SineAmplitudeX = 120.f;

	UPROPERTY(EditAnywhere, Category = "AI|Move")
	float SineFrequency = 1.5f;

	UPROPERTY(EditAnywhere, Category = "AI|Move")
	float DespawnZ = -800.f;
};
