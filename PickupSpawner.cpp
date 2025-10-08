#include "PickupSpawner.h"
#include "PickupActor.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

APickupSpawner::APickupSpawner()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    CornerA = CreateDefaultSubobject<USceneComponent>(TEXT("CornerA"));
    CornerB = CreateDefaultSubobject<USceneComponent>(TEXT("CornerB"));
    CornerC = CreateDefaultSubobject<USceneComponent>(TEXT("CornerC"));
    CornerD = CreateDefaultSubobject<USceneComponent>(TEXT("CornerD"));
    CornerA->SetupAttachment(Root);
    CornerB->SetupAttachment(Root);
    CornerC->SetupAttachment(Root);
    CornerD->SetupAttachment(Root);

    // Default offsets (move these in the level to your “four corners”)
    CornerA->SetRelativeLocation(FVector(800, 800, 0));
    CornerB->SetRelativeLocation(FVector(800, -800, 0));
    CornerC->SetRelativeLocation(FVector(-800, 800, 0));
    CornerD->SetRelativeLocation(FVector(-800, -800, 0));
}

void APickupSpawner::BeginPlay()
{
    Super::BeginPlay();

    Corners = { CornerA, CornerB, CornerC, CornerD };
    for (USceneComponent* C : Corners) { Occupants.Add(C, nullptr); }

    SpawnInitial();
}

void APickupSpawner::SpawnInitial()
{
    if (!PickupClass) return;

    // Shuffle corners so initial pair is random
    TArray<USceneComponent*> Shuffled = Corners;
    for (int32 i = 0; i < Shuffled.Num(); ++i)
    {
        int32 j = FMath::RandRange(i, Shuffled.Num() - 1);
        Shuffled.Swap(i, j);
    }

    int32 Spawned = 0;
    for (USceneComponent* C : Shuffled)
    {
        if (TrySpawnAt(C) && ++Spawned >= MaxActive) break;
    }
}

bool APickupSpawner::TrySpawnAt(USceneComponent* Corner)
{
    if (!Corner || !PickupClass) return false;
    if (Occupants.FindRef(Corner).IsValid()) return false;

    FTransform Xform = Corner->GetComponentTransform();
    APickupActor* P = GetWorld()->SpawnActor<APickupActor>(PickupClass, Xform);
    if (!P) return false;

    Occupants[Corner] = P;
    P->OnDestroyed.AddDynamic(this, &APickupSpawner::OnPickupDestroyed);
    return true;
}

USceneComponent* APickupSpawner::FindEmptyCorner() const
{
    for (auto& Pair : Occupants)
    {
        if (!Pair.Value.IsValid()) return Pair.Key;
    }
    return nullptr;
}

void APickupSpawner::SpawnOne()
{
    // Count active
    int32 Active = 0;
    for (auto& Pair : Occupants) if (Pair.Value.IsValid()) ++Active;
    if (Active >= MaxActive) return;

    if (USceneComponent* Corner = FindEmptyCorner())
    {
        TrySpawnAt(Corner);
    }
}

void APickupSpawner::OnPickupDestroyed(AActor* DestroyedActor)
{
    // Mark that corner empty
    for (auto& Pair : Occupants)
    {
        if (Pair.Value.Get() == DestroyedActor)
        {
            Pair.Value = nullptr;
            break;
        }
    }

    // Refill after a delay
    GetWorldTimerManager().SetTimer(RespawnTimer, this, &APickupSpawner::SpawnOne, RespawnDelay, false);
}
