#include "ATargetSpawner.h"
#include "Components/SceneComponent.h"
#include "ATargetDummy.h"

ATargetSpawner::ATargetSpawner()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    auto MakeSlot = [&](const TCHAR* Name, const FVector& Offset)
        {
            USceneComponent* C = CreateDefaultSubobject<USceneComponent>(Name);
            C->SetupAttachment(Root);
            C->SetRelativeLocation(Offset);
            return C;
        };

    // rough ring; move in editor where you want
    Slot0 = MakeSlot(TEXT("Slot0"), FVector(800, 0, 0));
    Slot1 = MakeSlot(TEXT("Slot1"), FVector(566, 566, 0));
    Slot2 = MakeSlot(TEXT("Slot2"), FVector(0, 800, 0));
    Slot3 = MakeSlot(TEXT("Slot3"), FVector(-566, 566, 0));
    Slot4 = MakeSlot(TEXT("Slot4"), FVector(-800, 0, 0));
    Slot5 = MakeSlot(TEXT("Slot5"), FVector(-566, -566, 0));
    Slot6 = MakeSlot(TEXT("Slot6"), FVector(0, -800, 0));
    Slot7 = MakeSlot(TEXT("Slot7"), FVector(566, -566, 0));
}

void ATargetSpawner::BeginPlay()
{
    Super::BeginPlay();
    Slots = { Slot0, Slot1, Slot2, Slot3, Slot4, Slot5, Slot6, Slot7 };
    SpawnAll();
}

void ATargetSpawner::SpawnAll()
{
    if (!TargetClass) return;

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    for (USceneComponent* C : Slots)
    {
        if (!C) continue;
        GetWorld()->SpawnActor<ATargetDummy>(TargetClass, C->GetComponentTransform(), Params);
    }
}
