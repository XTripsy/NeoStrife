// Fill out your copyright notice in the Description page of Project Settings.


#include "../Damage/NoneCCDamageType.h"

UNoneCCDamageType::UNoneCCDamageType()
{
	Super::SetDamageComponents(1.0f, 0.0f, eNoneCC);
}
