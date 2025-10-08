#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UDataTable;

UCLASS()
class BOMBBARD_API APickupActor : public AActor
{
    GENERATED_BODY()
public:
    APickupActor();

protected:
    UPROPERTY(VisibleAnywhere) USphereComponent* Sphere;
    UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Mesh;

    // Optional: wire to your data table row so the pickup knows what it is
    UPROPERTY(EditAnywhere, Category = "Item")
    UDataTable* ItemTable;

    UPROPERTY(EditAnywhere, Category = "Item")
    FName RowID; // e.g. "ball_0001"

    virtual void BeginPlay() override;

    UFUNCTION()
    void OnSphereOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);
};
