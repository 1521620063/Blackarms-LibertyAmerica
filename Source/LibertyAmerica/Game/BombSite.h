// Copyright LibertyAmerica. Bomb site volume (Task 2).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BombSite.generated.h"

/** A plant site (A/B). Validates whether a C4 may be planted here. */
UCLASS()
class LIBERTYAMERICA_API ABombSite : public AActor
{
	GENERATED_BODY()

public:
	/** Whether this site currently accepts a plant. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Bomb")
	bool bAllowPlant = true;

	bool IsValidPlantSite() const { return bAllowPlant; }
};