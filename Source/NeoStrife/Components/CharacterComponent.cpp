// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/CharacterComponent.h"
#include "MyDashComponent.h"

void UCharacterComponent::BeginPlay()
{
	Super::BeginPlay();

	UMyDashComponent* dashComp = GetOwner()->FindComponentByClass<UMyDashComponent>();
	if (dashComp)
	{
		dashComp->OnUpdateStamina.BindUObject(this, &UCharacterComponent::_UpdateStamina);
		dashComp->OnGetStamina.BindUObject(this, &UCharacterComponent::_GetStamina);
	}
}

void UCharacterComponent::_UpdateStamina(float value)
{
	_Stamina += value;
	_Stamina = FMath::Clamp(_Stamina, 0.0f, fMaxStamina);
	OnStaminaChange.Execute((_Stamina / 3) * .99f);
}

float UCharacterComponent::_GetStamina()
{
	return _Stamina;
}

void UCharacterComponent::UpdateHealth(float value, eDamageCrowdControl damageCC, float abilityTime)
{
	_Health -= value;
	int type = (value > 0)? 1 : 0;
	OnHealthChange.Execute((int)_Health, type);
}

float UCharacterComponent::_GetHealth()
{
	return _Health;
}

void UCharacterComponent::SetComponentIncrease(eComponentCategory component, float value)
{
	switch (component)
	{
		case eComponentHealth:
			_Health += value;
			_Health = FMath::Clamp(_Health, 0.0f, fMaxHealth);
			break;
		case eComponentStamina:
			_Stamina += value;
			_Stamina = FMath::Clamp(_Stamina, 0.0f, fMaxStamina);
			break;
		default:
			break;
	}
}

void UCharacterComponent::SetComponentDecrease(eComponentCategory component, float value, eDamageCrowdControl damageCC, float abilityTime)
{
	switch (component)
	{
		case eComponentHealth:
			_Health -= value;
			_Health = FMath::Clamp(_Health, 0.0f, fMaxHealth);
			break;
		case eComponentStamina:
			_Stamina -= value;
			_Stamina = FMath::Clamp(_Stamina, 0.0f, fMaxStamina);
			break;
		default:
			break;
	}

	switch (damageCC)
	{
		case eNoneCC:
			UE_LOG(LogTemp, Error, TEXT("NONE"));
			break;
		case eSlowCC:
			UE_LOG(LogTemp, Error, TEXT("SLOW"));
			GetWorld()->GetTimerManager().SetTimer(TimerLoopSlowCC, [this]() {DisableSlow();}, .01f, true);
			GetWorld()->GetTimerManager().SetTimer(TimerSlowCC, [this]() {EnableSlow();}, abilityTime, false);
			break;
		case eStuntCC:
			UE_LOG(LogTemp, Error, TEXT("STUNT"));
			GetWorld()->GetTimerManager().SetTimer(TimerLoopStuntCC, [this]() {DisableStunt();}, .01f, true);
			GetWorld()->GetTimerManager().SetTimer(TimerStuntCC, [this]() {EnableStunt();}, abilityTime, false);
			break;
		case eDisableCardCC:
			UE_LOG(LogTemp, Error, TEXT("DISABLE CARD"));
			DisableCard();
			GetWorld()->GetTimerManager().SetTimer(TimerDisableCardCC, [this]() {EnableCard();}, abilityTime, false);
			DisableCard();
			break;
		case eMaxCC:
			UE_LOG(LogTemp, Error, TEXT("NONE"));
			break;
		default:
			break;
	}
}

float UCharacterComponent::GetComponentCategory(eComponentCategory component)
{
	switch (component)
	{
		case eComponentHealth:
			return _Health;
			break;
		case eComponentStamina:
			return _Stamina;
			break;
		default:
			return 0;
			break;
	}

}

void UCharacterComponent::SetSlowFunction(std::function<void()> functionDisable, std::function<void()> functionEnable)
{
	EnableSlow = functionEnable;
	DisableSlow = functionDisable;
}

void UCharacterComponent::SetStuntFunction(std::function<void()> functionDisable, std::function<void()> functionEnable)
{
	EnableStunt = functionEnable;
	DisableStunt = functionDisable;
}

void UCharacterComponent::SetCardFunction(std::function<void()> functionDisable, std::function<void()> functionEnable)
{
	EnableCard = functionEnable;
	DisableCard = functionDisable;
}
