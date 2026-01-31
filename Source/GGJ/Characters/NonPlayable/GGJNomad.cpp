// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/NonPlayable/GGJNomad.h"

#include "Actors/GGJProjectile.h"

AGGJNomad::AGGJNomad()
{
}

void AGGJNomad::BeginPlay()
{
	Super::BeginPlay();
	SpawnTime = GetWorld()->GetTimeSeconds();
	SpawnLocation = GetActorLocation();
	StartFiring();
}

void AGGJNomad::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateMovement(DeltaSeconds);

	if (GetActorLocation().Z < DespawnZ)
	{
		Destroy();
	}
}

void AGGJNomad::UpdateMovement(float DeltaSeconds)
{
	FVector Loc = GetActorLocation();
	Loc.Z -= MoveSpeedZ * DeltaSeconds;

	if (MovePattern == EGGJEnemyMovePattern::SineDown)
	{
		const float T = GetWorld()->GetTimeSeconds() - SpawnTime;
		Loc.X = SpawnLocation.X + SineAmplitudeX * FMath::Sin(2.f * PI * SineFrequency * T);
	}

	SetActorLocation(Loc);
}

void AGGJNomad::StartFiring()
{
	if (!ProjectileClass || FireInterval <= 0.f)
	{
		return;
	}

	GetWorldTimerManager().SetTimer(
		FireTimer,
		this,
		&AGGJNomad::FireOnce,
		FireInterval,
		true,
		FireInterval
	);
}

void AGGJNomad::FireOnce()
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

		/*APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
		if (!PlayerPawn)
		{
			Projectile->Init(FVector::DownVector, GetTeam(), GetColorMask());
			return;
		}
		FVector Direction = PlayerPawn->GetActorLocation() - ProjectileSpawnLocation;
		Direction.Y = 0.f;
		Direction.Normalize();

		Direction.Z = FMath::Min(Direction.Z, -0.2f);
		Direction.Normalize();

		Projectile->Init(Direction, GetTeam(), GetColorMask());*/

		Projectile->Init(FVector::DownVector, GetTeam(), GetColorMask());

	}
}
