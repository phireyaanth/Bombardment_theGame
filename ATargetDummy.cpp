#include "ATargetDummy.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "BallProjectile.h"
#include "BombBardCharacter.h"

ATargetDummy::ATargetDummy()
{
    PrimaryActorTick.bCanEverTick = false;

    Collision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Collision"));
    Collision->InitCapsuleSize(34.f, 88.f);
    Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Collision->SetNotifyRigidBodyCollision(true); // enable hit events
    SetRootComponent(Collision);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(Collision);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // visuals only

    Collision->OnComponentHit.AddDynamic(this, &ATargetDummy::OnHit);
}

void ATargetDummy::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector,
    const FHitResult&)
{
    if (ABallProjectile* Proj = Cast<ABallProjectile>(OtherActor))
    {
        if (ABombBardCharacter* Shooter = Cast<ABombBardCharacter>(Proj->GetInstigator()))
        {
            Shooter->AddKill(1);
        }
        Destroy(); // remove target (optional: also destroy projectile)
        // Proj->Destroy();
    }
}
