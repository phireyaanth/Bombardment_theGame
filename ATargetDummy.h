#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class UCapsuleComponent;
class UStaticMeshComponent;
#include "ATargetDummy.generated.h"



UCLASS()
class BOMBBARD_API ATargetDummy : public AActor
{
    GENERATED_BODY()

public:
    ATargetDummy();

protected:
    UPROPERTY(VisibleAnywhere) UCapsuleComponent* Collision;
    UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Mesh; // use any mesh (cube/mannequin)

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, FVector NormalImpulse,
        const FHitResult& Hit);
};
