// Copyright LibertyAmerica. Match HUD (Task 3).
#pragma once

#include "CoreMinimal.h"
#include "Variant_Shooter/UI/ShooterUI.h"
#include "LAHUD.generated.h"

/** Extends the shooter UI with round / score / C4 readouts (wired in UMG BP). */
UCLASS()
class LIBERTYAMERICA_API ULAHUD : public UShooterUI
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintImplementableEvent, Category="LA")
	void UpdateRound(int32 RoundNumber, float TimeRemaining);

	UFUNCTION(BlueprintImplementableEvent, Category="LA")
	void UpdateScore(int32 ScoreT, int32 ScoreCT);

	UFUNCTION(BlueprintImplementableEvent, Category="LA")
	void UpdateC4(bool bPlanted, float DefuseProgress);
};