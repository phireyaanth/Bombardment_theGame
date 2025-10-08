#include "BallProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

ABallProjectile::ABallProjectile()
{
    PrimaryActorTick.bCanEverTick = false;

    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    Collision->InitSphereRadius(8.f);
    Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Collision->SetNotifyRigidBodyCollision(true);
    RootComponent = Collision;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
    Movement->InitialSpeed = 2200.f;
    Movement->MaxSpeed = 2200.f;
    Movement->bRotationFollowsVelocity = true;
    Movement->ProjectileGravityScale = 1.f; // tweak feel

    Collision->OnComponentHit.AddDynamic(this, &ABallProjectile::OnHit);
    InitialLifeSpan = LifeSeconds;
}

void ABallProjectile::BeginPlay()
{
    Super::BeginPlay();
}

void ABallProjectile::OnHit(UPrimitiveComponent*, AActor*, UPrimitiveComponent*, FVector, const FHitResult&)
{
    // Simple: vanish on first hit. Replace with damage/bounce if you want.
    Destroy();
}
