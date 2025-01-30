// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/CharacterComponent.h"

void UCharacterComponent::SetComponentIncrease(eComponentCategory component, float value)
{
	switch (component)
	{
		case eComponentHealth:
			fComponentHealth += value;
			fComponentHealth = FMath::Clamp(fComponentHealth, 0.0f, fMaxHealth);
			break;
		case eComponentStamina:
			fComponentStamina += value;
			fComponentStamina = FMath::Clamp(fComponentStamina, 0.0f, fMaxStamina);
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
			fComponentHealth -= value;
			fComponentHealth = FMath::Clamp(fComponentHealth, 0.0f, fMaxHealth);
			break;
		case eComponentStamina:
			fComponentStamina -= value;
			fComponentStamina = FMath::Clamp(fComponentStamina, 0.0f, fMaxStamina);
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
			return fComponentHealth;
			break;
		case eComponentStamina:
			return fComponentStamina;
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
