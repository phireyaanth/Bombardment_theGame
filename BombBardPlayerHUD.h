/* Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted. */

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BombBardPlayerHUD.generated.h"

class UTextBlock;


UCLASS(Abstract)
class BOMBBARD_API UBombBardPlayerHUD : public UUserWidget
{
    GENERATED_BODY()

public:
    /** Update HUD with current health. */
    void SetHealth(float CurrentHealth, float MaxHealth);

    /** Update HUD with current power. */
    void SetBall(float CurrentBalls, float MaxBalls);

    /** Widget to use to display current health. */
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    class UProgressBar* HealthBar;

    /** Widget to use to display current balls. */
    UPROPERTY(EditAnywhere, meta = (BindWidget))
    class UProgressBar* BallBar;

    void SetKills(int32 CurrentKills, int32 MaxKills);

    UPROPERTY(EditAnywhere, meta = (BindWidget))
    class UProgressBar* KillsBar;

    UPROPERTY(meta = (BindWidget)) UTextBlock* TargetsLeftText = nullptr;


};
