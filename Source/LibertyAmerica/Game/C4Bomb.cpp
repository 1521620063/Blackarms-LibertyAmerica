// Copyright LibertyAmerica. C4 bomb (Task 2).
#include "Game/C4Bomb.h"
#include "Game/BombSite.h"

bool AC4Bomb::Plant(ABombSite* Site)
{
	if (bPlanted || Site == nullptr || !Site->IsValidPlantSite())
	{
		return false;
	}
	bPlanted = true;
	return true;
}

void AC4Bomb::StartDefuse()
{
	if (bPlanted && !bDefused)
	{
		bDefusing = true;
	}
}

void AC4Bomb::InterruptDefuse()
{
	bDefusing = false;
	DefuseProgress = 0.0f;
}

void AC4Bomb::TickDefuse(float DeltaSeconds)
{
	if (!bDefusing || bDefused || DefuseTime <= 0.0f)
	{
		return;
	}
	DefuseProgress = FMath::Min(1.0f, DefuseProgress + DeltaSeconds / DefuseTime);
	if (DefuseProgress >= 1.0f)
	{
		bDefused = true;
		bDefusing = false;
	}
}