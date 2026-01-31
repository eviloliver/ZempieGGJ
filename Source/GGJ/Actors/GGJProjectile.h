// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Utils/GGJColor.h"
#include "GGJProjectile.generated.h"

class UPaperSpriteComponent;
class UBoxComponent;

UCLASS()
class GGJ_API AGGJProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGGJProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	void Init(const FVector& InDirection, EGGJTeam InTeam, uint8 InColorMask);

private:
	UFUNCTION()
	void OnOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Collision", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UBoxComponent> Collision;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPaperSpriteComponent> Sprite;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	float Speed = 300.f;

	// TODO: Remove HardCoding
	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	float DespawnZMax = 1200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	float DespawnZMin = -1200.f;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	bool bDestroyOnHit = true;

	UPROPERTY(VisibleInstanceOnly, Category = "Projectile")
	FVector Direction = FVector(0.f, 0.f, 1.f);

	UPROPERTY(VisibleInstanceOnly, Category = "Projectile")
	EGGJTeam Team = EGGJTeam::None;

	UPROPERTY(VisibleInstanceOnly, Category = "Color")
	uint8 ColorMask = 0;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	int32 Damage = 4;

};
