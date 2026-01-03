// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <CoreMinimal.h>
#include <Engine/Engine.h>
#include <Components/ActorComponent.h>
#include <TimerManager.h>
#include <functional>
#include "../Interface/InterfaceDamage.h"
#include "CharacterComponent.generated.h"

// delegate stamina
DECLARE_DELEGATE_OneParam(FOnUpdateStaminaChanged, float);

// delegate health
DECLARE_DELEGATE_TwoParams(FOnUpdateHealthChanged, int, int);

enum eComponentCategory
{
	eComponentHealth,
	eComponentStamina
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UCharacterComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	float _Health, _Stamina;
	FTimerHandle TimerSlowCC, TimerStuntCC, TimerDisableCardCC;

public:
	FTimerHandle TimerLoopSlowCC, TimerLoopStuntCC;
	float fMaxVelocity = 300;
	float fMaxHealth, fMaxStamina;

	FOnUpdateStaminaChanged OnStaminaChange;
	FOnUpdateHealthChanged OnHealthChange;

	std::function<void()> DisableSlow, EnableSlow;
	void SetSlowFunction(std::function<void()> functionDisable, std::function<void()> functionEnable);
	std::function<void()> DisableStunt, EnableStunt;
	void SetStuntFunction(std::function<void()> functionDisable, std::function<void()> functionEnable);
	std::function<void()> DisableCard, EnableCard; 
	void SetCardFunction(std::function<void()> functionDisable, std::function<void()> functionEnable);

private:
	virtual void BeginPlay() override;
	void _UpdateStamina(float value);
	float _GetStamina();
	float _GetHealth();

public:
	void UpdateHealth(float value, eDamageCrowdControl damageCC, float abilityTime);
	void SetComponentIncrease(eComponentCategory component, float value);
	void SetComponentDecrease(eComponentCategory component, float value, eDamageCrowdControl damageCC, float abilityTime);
	float GetComponentCategory(eComponentCategory component);

};
