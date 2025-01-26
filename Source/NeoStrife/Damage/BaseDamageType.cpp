// Fill out your copyright notice in the Description page of Project Settings.


#include "../Damage/BaseDamageType.h"

UBaseDamageType::UBaseDamageType()
{
	DamageComponents.fDamage = 0.0f;
	DamageComponents.eDamageType = eNoneCC;
}

void UBaseDamageType::SetDamageComponents(float damage, float abilityTime, eDamageCrowdControl eDamageCC)
{
	DamageComponents.fDamage = damage;
	DamageComponents.fAbilityTime = abilityTime;
	DamageComponents.eDamageType = eDamageCC;
}
