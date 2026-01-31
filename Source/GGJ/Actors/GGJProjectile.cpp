// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/GGJProjectile.h"

#include "PaperSpriteComponent.h"
#include "Characters/GGJCharacterBase.h"
#include "Components/BoxComponent.h"

// Sets default values
AGGJProjectile::AGGJProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	SetRootComponent(Collision);

	Collision->InitBoxExtent(FVector(10.f, 10.f, 10.f));
	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Collision->SetCollisionObjectType(ECC_WorldDynamic);
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	Collision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Collision->OnComponentBeginOverlap.AddDynamic(this, &AGGJProjectile::OnOverlap);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Collision);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void AGGJProjectile::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGGJProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FVector Delta = Direction * Speed * DeltaTime;
	AddActorWorldOffset(Delta, true);

	const float Z = GetActorLocation().Z;
	if (Z > DespawnZMax || Z < DespawnZMin)
	{
		Destroy();
	}
}

void AGGJProjectile::Init(const FVector& InDirection, EGGJTeam InTeam, uint8 InColorMask)
{
	Direction = InDirection.GetSafeNormal();
	Team = InTeam;
	ColorMask = InColorMask;

	if (Sprite)
	{
		Sprite->SetSpriteColor(ColorFromMask(ColorMask));
	}

	if (AActor* MyOwner = GetOwner())
	{
		Collision->IgnoreActorWhenMoving(MyOwner, true);
	}
}

void AGGJProjectile::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	if (!OtherActor || OtherActor == this || OtherActor == GetOwner())
	{
		return;
	}

	AGGJCharacterBase* Target = Cast<AGGJCharacterBase>(OtherActor);
	if (!Target)
	{
		return;
	}

	Target->ApplyColorDamage(Team, ColorMask, Damage);

	if (bDestroyOnHit)
	{
		Destroy();
	}
}

