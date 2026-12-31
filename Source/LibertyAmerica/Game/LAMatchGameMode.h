// Copyright LibertyAmerica. Match round state machine (Task 1).
#pragma once

#include "CoreMinimal.h"
#include "Variant_Shooter/ShooterGameMode.h"
#include "Game/LARulesTypes.h"
#include "LAMatchGameMode.generated.h"

/**
 *  Round-based match game mode: Warmup -> Live -> RoundEnd -> MatchEnd.
 *  Reuses AShooterGameMode team scores.
 */
UCLASS()
class LIBERTYAMERICA_API ALAMatchGameMode : public AShooterGameMode
{
	GENERATED_BODY()

public:
	ALAMatchGameMode();

	void StartWarmup();
	void StartLiveRound();
	void EndRound(ELATeam Winner);
	void OnRoundTimeout();

	ELARoundPhase GetRoundPhase() const { return RoundPhase; }
	int32 GetScore(ELATeam Team) const { return TeamScores.FindRef(static_cast<uint8>(Team)); }

protected:
	ELARoundPhase RoundPhase = ELARoundPhase::Warmup;
};