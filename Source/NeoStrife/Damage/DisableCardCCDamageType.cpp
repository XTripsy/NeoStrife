// Fill out your copyright notice in the Description page of Project Settings.


#include "../Damage/DisableCardCCDamageType.h"

UDisableCardCCDamageType::UDisableCardCCDamageType()
{
	Super::SetDamageComponents(0.0f, 2.0f, eDisableCardCC);
}
