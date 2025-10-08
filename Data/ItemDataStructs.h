#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ItemDataStructs.generated.h"

UENUM(BlueprintType)                                  // <- add BlueprintType
enum class EItemQuality : uint8
{
    Normal UMETA(DisplayName = "Normal")
};

UENUM(BlueprintType)                                  // <- add BlueprintType
enum class EItemType : uint8
{
    Weapon UMETA(DisplayName = "Weapon")
};

USTRUCT(BlueprintType)                                // <- add BlueprintType
struct FItemStatistics
{
    GENERATED_BODY()                                  // <- use GENERATED_BODY
        UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Damage = 0.f;                               // (Capital D by convention)
};

USTRUCT(BlueprintType)
struct FItemTextData
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Description;
};

USTRUCT(BlueprintType)
struct FItemAssetData
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UTexture2D* Icon = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UStaticMesh* Mesh = nullptr;
};

USTRUCT(BlueprintType)                                // <- must be BlueprintType
struct FItemData : public FTableRowBase               // <- derives from FTableRowBase (good)
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Data")
    FName ID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Data")
    EItemType ItemType = EItemType::Weapon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Data")
    EItemQuality ItemQuality = EItemQuality::Normal;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Data")
    FItemStatistics ItemStatistics;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Data")
    FItemTextData TextData;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Data")
    FItemAssetData AssetData;
};
