// Copyright LibertyAmerica. C4 bomb (Task 2).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "C4Bomb.generated.h"

class ABombSite;

/** Plantable C4 with defuse progress and interruption. */
UCLASS()
class LIBERTYAMERICA_API AC4Bomb : public AActor
{
	GENERATED_BODY()

public:
	/** Seconds of continuous defuse required. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bomb", meta=(ClampMin=0.1))
	float DefuseTime = 5.0f;

	bool Plant(ABombSite* Site);
	void StartDefuse();
	void InterruptDefuse();
	void TickDefuse(float DeltaSeconds);

	bool IsPlanted() const { return bPlanted; }
	bool IsDefused() const { return bDefused; }
	float GetDefuseProgress() const { return DefuseProgress; }

protected:
	bool bPlanted = false;
	bool bDefused = false;
	bool bDefusing = false;
	float DefuseProgress = 0.0f;
};