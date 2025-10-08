#include "BombBardPlayerHUD.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"   


void UBombBardPlayerHUD::SetHealth(float CurrentHealth, float MaxHealth) {
	if (HealthBar) {
		HealthBar->SetPercent(CurrentHealth / MaxHealth);

	}
}

void UBombBardPlayerHUD::SetBall(float CurrBalls, float MaxBall) {
	if (BallBar) {
		BallBar->SetPercent(CurrBalls / MaxBall);
	}
}

void UBombBardPlayerHUD::SetKills(int32 CurrentKills, int32 MaxKills)
{
    const int32 Remaining = FMath::Max(0, MaxKills - CurrentKills);

    // Progress bar now shows "targets left" as a fraction of MaxKills
    if (KillsBar && MaxKills > 0)
    {
        KillsBar->SetPercent(static_cast<float>(Remaining) / static_cast<float>(MaxKills));
    }

    if (TargetsLeftText)
    {
        TargetsLeftText->SetText(
            FText::Format(NSLOCTEXT("HUD", "TargetsLeft", "Targets Left: {0}"),
                FText::AsNumber(Remaining))
        );
    }
}
