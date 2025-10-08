#include "BombBardPlayerHUD.h"
#include "Components/ProgressBar.h"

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
	if (KillsBar && MaxKills > 0)
	{
		KillsBar->SetPercent(float(CurrentKills) / float(MaxKills));
	}
}
