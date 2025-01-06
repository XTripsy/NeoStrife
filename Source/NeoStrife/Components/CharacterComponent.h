// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterComponent.generated.h"

enum eComponentCategory
{
	eComponentHealth,
	eComponentStamina
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UCharacterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	void SetComponentIncrease(eComponentCategory component, float value);
	void SetComponentDecrease(eComponentCategory component, float value);
	float GetComponentCategory(eComponentCategory component);

private:
	float fComponentHealth;
	float fComponentStamina;
};
