#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BallProjectile.generated.h"

UCLASS()
class BOMBBARD_API ABallProjectile : public AActor
{
    GENERATED_BODY()

public:
    ABallProjectile();

protected:
    UPROPERTY(VisibleAnywhere) class USphereComponent* Collision;
    UPROPERTY(VisibleAnywhere) class UStaticMeshComponent* Mesh;
    UPROPERTY(VisibleAnywhere) class UProjectileMovementComponent* Movement;

    UPROPERTY(EditDefaultsOnly, Category = "Projectile")
    float LifeSeconds = 5.f;

    virtual void BeginPlay() override;

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, FVector NormalImpulse,
        const FHitResult& Hit);
};
