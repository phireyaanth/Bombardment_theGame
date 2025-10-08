// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ItemDataStructs.h"
#include <BombBardCharacter.h>
#include "ItemBase.generated.h"


/**
 * 
 */
UCLASS()
class BOMBBARD_API UItemBase : public UObject
{
	GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, Category = "Item Data", meta = (UIMin=1, UIMax=100))
    int32 Quantity;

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

    UItemBase();

    UFUNCTION(Category = "Item")
    UItemBase* CreateItemCopy();
    
    UFUNCTION(Category = "Item")
    void SetQuantity(const int32 NewQuantity);

    UFUNCTION(Category = "Item")
    virtual void Use(ABombBardCharacter* Character);

protected:

    bool operator==(const FName& OtherID) const
    {
        return ID == OtherID;
    }
	
};
