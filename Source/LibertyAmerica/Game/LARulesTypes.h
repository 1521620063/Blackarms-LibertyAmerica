// Copyright LibertyAmerica. Shared match rules types (Task 1).
#pragma once

#include "CoreMinimal.h"
#include "LARulesTypes.generated.h"

UENUM(BlueprintType)
enum class ELARoundPhase : uint8
{
	Warmup,
	Live,
	RoundEnd,
	MatchEnd
};

UENUM(BlueprintType)
enum class ELATeam : uint8
{
	T,
	CT
};