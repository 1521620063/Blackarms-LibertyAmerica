// Copyright LibertyAmerica. RED tests for LA character armor / defuse kit (Task 3).
#include "CoreMinimal.h"
#include "Tests/LATestBase.h"
#include "Game/LACharacter.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLAArmorTest, "LibertyAmerica.Character.ArmorReduction", LA_TEST_FLAGS)
bool FLAArmorTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("no armor full damage"), ALACharacter::ApplyArmor(100.0f, 0.0f), 100.0f);
	TestEqual(TEXT("full armor half damage"), ALACharacter::ApplyArmor(100.0f, 100.0f), 50.0f);
	TestEqual(TEXT("half armor 75%"), ALACharacter::ApplyArmor(100.0f, 50.0f), 75.0f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLADefuseKitTest, "LibertyAmerica.Character.DefuseKit", LA_TEST_FLAGS)
bool FLADefuseKitTest::RunTest(const FString& Parameters)
{
	ALACharacter* C = NewObject<ALACharacter>();
	TestEqual(TEXT("no kit base time"), C->GetDefuseTime(5.0f), 5.0f);
	C->SetDefuseKit(true);
	TestTrue(TEXT("has kit"), C->HasDefuseKit());
	TestEqual(TEXT("kit halves time"), C->GetDefuseTime(5.0f), 2.5f);
	return true;
}