// Fill out your copyright notice in the Description page of Project Settings.


#include "../Damage/SlowCCDamageType.h"
#include "SlowCCDamageType.h"

USlowCCDamageType::USlowCCDamageType()
{
	Super::SetDamageComponents(1.0f, 3.0f, eSlowCC);
}
