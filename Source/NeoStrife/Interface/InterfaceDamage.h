// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InterfaceDamage.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInterfaceDamage : public UInterface
{
	GENERATED_BODY()
};

enum eDamageCrowdControl
{
	eNoneCC,
	eSlowCC,
	eStuntCC,
	eDisableCardCC,
	eMaxCC
};

struct FDamageComponents
{
public:
	float fDamage;
	float fAbilityTime;
	eDamageCrowdControl eDamageType;

	FDamageComponents()
		: fDamage(0.0f), fAbilityTime(0.0f), eDamageType(eDamageCrowdControl::eNoneCC)
	{}
};

class NEOSTRIFE_API IInterfaceDamage
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual FDamageComponents IDamageComponents() const = 0;
};
