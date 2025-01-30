// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "../Interface/InterfaceDamage.h"
#include "Engine/Engine.h"
#include "TimerManager.h"
#include <functional>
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
	void SetComponentDecrease(eComponentCategory component, float value, eDamageCrowdControl damageCC, float abilityTime);
	float GetComponentCategory(eComponentCategory component);

private:
	float fComponentHealth, fComponentStamina;
	FTimerHandle TimerSlowCC, TimerStuntCC, TimerDisableCardCC;

public:
	FTimerHandle TimerLoopSlowCC, TimerLoopStuntCC;
	float fMaxVelocity = 300;
	float fMaxHealth, fMaxStamina;

	std::function<void()> DisableSlow, EnableSlow;
	void SetSlowFunction(std::function<void()> functionDisable, std::function<void()> functionEnable);
	std::function<void()> DisableStunt, EnableStunt;
	void SetStuntFunction(std::function<void()> functionDisable, std::function<void()> functionEnable);
	std::function<void()> DisableCard, EnableCard; 
	void SetCardFunction(std::function<void()> functionDisable, std::function<void()> functionEnable);
};
