// Copyright LibertyAmerica. Player character extensions (Task 3).
#include "Game/LACharacter.h"
#include "Variant_Shooter/Weapons/ShooterWeapon.h"

float ALACharacter::ApplyArmor(float Damage, float ArmorValue)
{
	const float Reduction = FMath::Clamp(ArmorValue, 0.0f, 100.0f) / 100.0f * 0.5f;
	return Damage * (1.0f - Reduction);
}

float ALACharacter::GetDefuseTime(float BaseSeconds) const
{
	return bDefuseKit ? BaseSeconds * 0.5f : BaseSeconds;
}

void ALACharacter::BuyWeapon(TSubclassOf<AShooterWeapon> WeaponClass)
{
	if (WeaponClass)
	{
		AddWeaponClass(WeaponClass);
	}
}