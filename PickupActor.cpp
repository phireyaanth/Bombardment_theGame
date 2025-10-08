#include "PickupActor.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DataTable.h"

// adjust include path to where your struct file actually is:
#include "Data/ItemDataStructs.h"
#include "BombBardCharacter.h"

APickupActor::APickupActor()
{
    PrimaryActorTick.bCanEverTick = false;

    Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
    RootComponent = Sphere;
    Sphere->InitSphereRadius(60.f);
    Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    Sphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APickupActor::BeginPlay()
{
    Super::BeginPlay();
    Sphere->OnComponentBeginOverlap.AddDynamic(this, &APickupActor::OnSphereOverlap);

    // Optional: set mesh from data table row
    if (ItemTable && RowID != NAME_None)
    {
        if (const FItemData* Row = ItemTable->FindRow<FItemData>(RowID, TEXT("Pickup Init")))
        {
            if (Row->AssetData.Mesh) { Mesh->SetStaticMesh(Row->AssetData.Mesh); }
        }
    }
}

void APickupActor::OnSphereOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (ABombBardCharacter* Char = Cast<ABombBardCharacter>(OtherActor))
    {
        // EASIEST give: bump balls and destroy. Use whatever API you have.
        // If you don't have getters/setters yet, just expose a method like AddBalls(float).
        // Char->AddBalls(1.f);

        GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Green, TEXT("Picked up!"));
        Char->AddBalls(1.f);   // or whatever amount
        Destroy();
    }
}
