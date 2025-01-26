// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/DamageType.h"
#include "../Interface/InterfaceDamage.h"
#include "BaseDamageType.generated.h"

UCLASS()
class NEOSTRIFE_API UBaseDamageType : public UDamageType, public IInterfaceDamage
{
	GENERATED_BODY()

public:
	UBaseDamageType();
    FDamageComponents DamageComponents;

protected:
	void SetDamageComponents(float damage, float abilityTime, eDamageCrowdControl eDamageCC);

public:
    virtual FDamageComponents IDamageComponents() const override { return DamageComponents; }
	
};
