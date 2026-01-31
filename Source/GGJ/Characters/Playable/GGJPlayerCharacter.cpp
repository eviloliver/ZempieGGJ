// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Playable/GGJPlayerCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Actors/GGJProjectile.h"
#include "Components/InputComponent.h"
#include "Components/SphereComponent.h"
#include "Game/GGJGameModeBase.h"

void AGGJPlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	APlayerController* PlayerController = GetController<APlayerController>();
	if (PlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* InputSubsystem = PlayerController->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		if (InputSubsystem)
		{
			InputSubsystem->RemoveMappingContext(InputMappingContext);
			InputSubsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
	
}

void AGGJPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComp)
	{
		EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGGJPlayerCharacter::HandleMoveInput);
		// EnhancedInputComp->BindAction(MoveAction, ETriggerEvent::Ongoing, this, &AGGJPlayerCharacter::HandleMoveInput);

		EnhancedInputComp->BindAction(FireAction, ETriggerEvent::Started, this, &AGGJPlayerCharacter::HandleFireStarted);
		EnhancedInputComp->BindAction(FireAction, ETriggerEvent::Completed, this, &AGGJPlayerCharacter::HandleFireCompleted);

		EnhancedInputComp->BindAction(ToggleRAction, ETriggerEvent::Started, this, &AGGJPlayerCharacter::HandleToggleRInput);
		EnhancedInputComp->BindAction(ToggleGAction, ETriggerEvent::Started, this, &AGGJPlayerCharacter::HandleToggleGInput);
		EnhancedInputComp->BindAction(ToggleBAction, ETriggerEvent::Started, this, &AGGJPlayerCharacter::HandleToggleBInput);
	}

}

void AGGJPlayerCharacter::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (bIsDead || !OtherActor)
	{
		return;
	}
	if (AGGJCharacterBase* OtherChar = Cast<AGGJCharacterBase>(OtherActor))
	{
		if (OtherChar->GetTeam() == EGGJTeam::Enemy)
		{
			bIsDead = true;

			if (Collision)
			{
				Collision->SetGenerateOverlapEvents(false);
				Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			}

			Die();
		}
	}
}

int32 AGGJPlayerCharacter::ApplyColorDamage(EGGJTeam AttackerTeam, uint8 AttackMask, int32 BaseDamage)
{
	int32 Delta = Super::ApplyColorDamage(AttackerTeam, AttackMask, BaseDamage);
	OnHpChanged.Broadcast(HP, MaxHP);
	return Delta;
}

void AGGJPlayerCharacter::Die()
{
	if (AGGJGameModeBase* GM = GetWorld()->GetAuthGameMode<AGGJGameModeBase>())
	{
		GM->HandlePlayerDead();
		return;
	}

	Super::Die();
}

void AGGJPlayerCharacter::HandleMoveInput(const FInputActionValue& InputActionValue)
{
	float InputValue = InputActionValue.Get<float>();
	if (FMath::IsNearlyZero(InputValue))
	{
		return;
	}

	const float DeltaTime = GetWorld()->GetDeltaSeconds();

	FVector Location = GetActorLocation();
	Location.X += InputValue * MoveSpeed * DeltaTime;
	Location.X = FMath::Clamp(Location.X, -550, 550);
	SetActorLocation(Location);

}

void AGGJPlayerCharacter::HandleFireStarted()
{
	FireOnce();

	if (bHoldToAutoFire && FireInterval > 0.f)
	{
		GetWorldTimerManager().SetTimer(
			FireTimerHandle,
			this,
			&AGGJPlayerCharacter::FireOnce,
			FireInterval,
			true,
			FireInterval
		);
	}
}

void AGGJPlayerCharacter::HandleFireCompleted()
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AGGJPlayerCharacter::HandleToggleRInput()
{
	UE_LOG(LogTemp, Warning, TEXT("R"));
	ToggleColor(EGGJColorBit::R);
}

void AGGJPlayerCharacter::HandleToggleGInput()
{
	UE_LOG(LogTemp, Warning, TEXT("G"));
	ToggleColor(EGGJColorBit::G);
}

void AGGJPlayerCharacter::HandleToggleBInput()
{
	UE_LOG(LogTemp, Warning, TEXT("B"));
	ToggleColor(EGGJColorBit::B);
}

void AGGJPlayerCharacter::ToggleColor(EGGJColorBit ColorBit)
{
	ColorMask ^= ToMask(ColorBit);
	OnToggleChanged.Broadcast(ColorMask);
	ChangeColor();
}

void AGGJPlayerCharacter::FireOnce()
{
	if (!ProjectileClass)
	{
		return;
	}
	if (!GetWorld())
	{
		return;
	}

	FVector SpawnLocation = GetActorLocation() + MuzzleOffset;
	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.Instigator = this;

	AGGJProjectile* Projectile = GetWorld()->SpawnActor<AGGJProjectile>(ProjectileClass, SpawnLocation, FRotator::ZeroRotator, Params);
	if (Projectile)
	{
		Projectile->Init(FVector::UpVector, EGGJTeam::Player, ColorMask);
		UE_LOG(LogTemp, Warning, TEXT("%d"), ColorMask);
	}
}
