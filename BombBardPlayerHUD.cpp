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