#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupSpawner.generated.h"

class APickupActor;
class USceneComponent;

UCLASS()
class BOMBBARD_API APickupSpawner : public AActor
{
    GENERATED_BODY()
public:
    APickupSpawner();

protected:
    UPROPERTY(VisibleAnywhere) USceneComponent* Root;

    // 4 corner markers you can position in the level
    UPROPERTY(VisibleAnywhere, Category = "Spawn Points") USceneComponent* CornerA;
    UPROPERTY(VisibleAnywhere, Category = "Spawn Points") USceneComponent* CornerB;
    UPROPERTY(VisibleAnywhere, Category = "Spawn Points") USceneComponent* CornerC;
    UPROPERTY(VisibleAnywhere, Category = "Spawn Points") USceneComponent* CornerD;

    // What to spawn (set in Details to your BP or C++ pickup class)
    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSubclassOf<APickupActor> PickupClass;

    // Keep at most this many active
    UPROPERTY(EditAnywhere, Category = "Spawning")
    int32 MaxActive = 2;

    // Delay before refilling after one is collected
    UPROPERTY(EditAnywhere, Category = "Spawning")
    float RespawnDelay = 3.f;

    // Internals
    TArray<USceneComponent*> Corners;
    TMap<USceneComponent*, TWeakObjectPtr<APickupActor>> Occupants;
    FTimerHandle RespawnTimer;

    virtual void BeginPlay() override;

    void SpawnInitial();
    void SpawnOne();
    bool TrySpawnAt(USceneComponent* Corner);
    USceneComponent* FindEmptyCorner() const;

    UFUNCTION()
    void OnPickupDestroyed(AActor* DestroyedActor);
};
