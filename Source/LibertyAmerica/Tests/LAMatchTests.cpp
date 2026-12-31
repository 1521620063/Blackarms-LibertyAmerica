// Copyright LibertyAmerica. RED test for match round state machine (Task 1).
#include "CoreMinimal.h"
#include "Tests/LATestBase.h"
#include "Game/LAMatchGameMode.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLARoundTransitionTest, "LibertyAmerica.Match.RoundTransition", LA_TEST_FLAGS)
bool FLARoundTransitionTest::RunTest(const FString& Parameters)
{
	ALAMatchGameMode* GM = NewObject<ALAMatchGameMode>();
	GM->StartWarmup();
	TestEqual(TEXT("warmup phase"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::Warmup);
	GM->StartLiveRound();
	TestEqual(TEXT("live phase"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::Live);
	GM->EndRound(ELATeam::T);
	TestEqual(TEXT("roundend phase"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::RoundEnd);
	TestEqual(TEXT("T score after win"), GM->GetScore(ELATeam::T), 1);
	TestEqual(TEXT("CT score unchanged"), GM->GetScore(ELATeam::CT), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLARoundTimeoutTest, "LibertyAmerica.Match.TimeoutAndSwap", LA_TEST_FLAGS)
bool FLARoundTimeoutTest::RunTest(const FString& Parameters)
{
	ALAMatchGameMode* GM = NewObject<ALAMatchGameMode>();
	GM->StartLiveRound();
	GM->OnRoundTimeout(); // CT wins by default on timeout (defenders hold)
	TestEqual(TEXT("timeout CT score"), GM->GetScore(ELATeam::CT), 1);
	TestEqual(TEXT("timeout phase"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::RoundEnd);
	return true;
}