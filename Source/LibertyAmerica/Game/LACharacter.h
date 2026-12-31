// Copyright LibertyAmerica. Player character extensions (Task 3).
#pragma once

#include "CoreMinimal.h"
#include "Variant_Shooter/ShooterCharacter.h"
#include "LACharacter.generated.h"

class AShooterWeapon;

/** Adds armor, defuse kit and buy-menu on top of the shooter character. */
UCLASS()
class LIBERTYAMERICA_API ALACharacter : public AShooterCharacter
{
	GENERATED_BODY()

public:
	/** Armor 0..100; each point reduces damage by 0.5%. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="LA", meta=(ClampMin=0, ClampMax=100))
	float Armor = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="LA")
	bool bDefuseKit = false;

	void SetArmor(float Value) { Armor = FMath::Clamp(Value, 0.0f, 100.0f); }
	void SetDefuseKit(bool bHas) { bDefuseKit = bHas; }
	bool HasDefuseKit() const { return bDefuseKit; }

	/** Pure armor math: up to 50% reduction at full armor. */
	static float ApplyArmor(float Damage, float ArmorValue);

	/** Defuse time halved with kit. */
	float GetDefuseTime(float BaseSeconds) const;

	/** Buy-menu entry: grant a weapon class. */
	UFUNCTION(BlueprintCallable, Category="LA")
	void BuyWeapon(TSubclassOf<AShooterWeapon> WeaponClass);
};