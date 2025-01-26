// Fill out your copyright notice in the Description page of Project Settings.


#include "../Damage/StuntCCDamageType.h"

UStuntCCDamageType::UStuntCCDamageType()
{
	Super::SetDamageComponents(1.0f, 4.0f, eStuntCC);
}
