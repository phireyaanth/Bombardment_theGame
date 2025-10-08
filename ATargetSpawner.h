#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class USceneComponent;
class ATargetDummy;
#include "ATargetSpawner.generated.h"



UCLASS()
class BOMBBARD_API ATargetSpawner : public AActor
{
    GENERATED_BODY()

public:
    ATargetSpawner();

protected:
    UPROPERTY(VisibleAnywhere) USceneComponent* Root;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot0;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot1;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot2;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot3;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot4;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot5;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot6;
    UPROPERTY(VisibleAnywhere, Category = "Slots") USceneComponent* Slot7;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSubclassOf<ATargetDummy> TargetClass;

    TArray<USceneComponent*> Slots;

    virtual void BeginPlay() override;
    void SpawnAll();
};
