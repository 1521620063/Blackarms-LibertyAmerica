// Copyright LibertyAmerica. Match round state machine (Task 1).
#include "Game/LAMatchGameMode.h"

ALAMatchGameMode::ALAMatchGameMode()
{
	RoundPhase = ELARoundPhase::Warmup;
	TeamScores.Add(static_cast<uint8>(ELATeam::T), 0);
	TeamScores.Add(static_cast<uint8>(ELATeam::CT), 0);
}

void ALAMatchGameMode::StartWarmup()
{
	RoundPhase = ELARoundPhase::Warmup;
}

void ALAMatchGameMode::StartLiveRound()
{
	RoundPhase = ELARoundPhase::Live;
}

void ALAMatchGameMode::EndRound(ELATeam Winner)
{
	IncrementTeamScore(static_cast<uint8>(Winner));
	RoundPhase = ELARoundPhase::RoundEnd;
}

void ALAMatchGameMode::OnRoundTimeout()
{
	// Defenders hold by default on timeout.
	EndRound(ELATeam::CT);
}