// Copyright LibertyAmerica. RED tests for C4 bomb + bomb site (Task 2).
#include "CoreMinimal.h"
#include "Tests/LATestBase.h"
#include "Game/C4Bomb.h"
#include "Game/BombSite.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLAC4PlantTest, "LibertyAmerica.C4.PlantRules", LA_TEST_FLAGS)
bool FLAC4PlantTest::RunTest(const FString& Parameters)
{
	AC4Bomb* B = NewObject<AC4Bomb>();
	TestFalse(TEXT("starts unplanted"), B->IsPlanted());
	TestFalse(TEXT("null site rejected"), B->Plant(nullptr));
	TestFalse(TEXT("still unplanted after null"), B->IsPlanted());

	ABombSite* Site = NewObject<ABombSite>();
	TestTrue(TEXT("valid site plants"), B->Plant(Site));
	TestTrue(TEXT("planted"), B->IsPlanted());
	TestFalse(TEXT("duplicate plant rejected"), B->Plant(Site));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLAC4DefuseTest, "LibertyAmerica.C4.DefuseInterrupt", LA_TEST_FLAGS)
bool FLAC4DefuseTest::RunTest(const FString& Parameters)
{
	AC4Bomb* B = NewObject<AC4Bomb>();
	ABombSite* Site = NewObject<ABombSite>();
	B->Plant(Site);
	B->StartDefuse();
	B->TickDefuse(1.0f);
	TestTrue(TEXT("partial progress"), B->GetDefuseProgress() > 0.0f);
	B->InterruptDefuse();
	TestFalse(TEXT("interrupt not defused"), B->IsDefused());
	TestEqual(TEXT("progress reset"), B->GetDefuseProgress(), 0.0f);
	B->StartDefuse();
	B->TickDefuse(100.0f);
	TestTrue(TEXT("full defuse"), B->IsDefused());
	return true;
}