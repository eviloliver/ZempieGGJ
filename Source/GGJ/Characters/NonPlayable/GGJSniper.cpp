// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NonPlayable/GGJSniper.h"

#include "Actors/GGJProjectile.h"
#include "Kismet/GameplayStatics.h"

AGGJSniper::AGGJSniper()
{
}

void AGGJSniper::BeginPlay()
{
	Super::BeginPlay();
	SpawnTime = GetWorld()->GetTimeSeconds();
	SpawnLocation = GetActorLocation();
	StartFiring();
}

void AGGJSniper::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateMovement(DeltaSeconds);

	if (GetActorLocation().Z < DespawnZ)
	{
		Destroy();
	}
}

void AGGJSniper::UpdateMovement(float DeltaSeconds)
{
	FVector Loc = GetActorLocation();
	Loc.Z -= MoveSpeedZ * DeltaSeconds;

	SetActorLocation(Loc);
}

void AGGJSniper::StartFiring()
{
	if (!ProjectileClass || FireInterval <= 0.f)
	{
		return;
	}

	GetWorldTimerManager().SetTimer(
		FireTimer,
		this,
		&AGGJSniper::FireOnce,
		FireInterval,
		true,
		FireInterval
	);
}

void AGGJSniper::FireOnce()
{
	if (!ProjectileClass || !GetWorld())
	{
		return;
	}

	FActorSpawnParameters Params;
	Params.Owner = this;

	const FVector ProjectileSpawnLocation = GetActorLocation();

	AGGJProjectile* Projectile = GetWorld()->SpawnActor<AGGJProjectile>(
		ProjectileClass,
		ProjectileSpawnLocation,
		FRotator::ZeroRotator,
		Params
	);

	if (Projectile)
	{
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
		if (!PlayerPawn)
		{
			Projectile->Init(FVector::DownVector, GetTeam(), GetColorMask());
			return;
		}
		FVector Direction = PlayerPawn->GetActorLocation() - ProjectileSpawnLocation;
		Direction.Y = 0.f;
		Direction.Normalize();

		Direction.Z = FMath::Min(Direction.Z, -0.6f);
		Direction.Normalize();

		Projectile->Init(Direction, GetTeam(), GetColorMask());
	}
}
