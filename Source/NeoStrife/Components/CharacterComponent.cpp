// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/CharacterComponent.h"

void UCharacterComponent::SetComponentIncrease(eComponentCategory component, float value)
{
	switch (component)
	{
		case eComponentHealth:
			fComponentHealth += value;
			break;
		case eComponentStamina:
			fComponentStamina += value;
			break;
		default:
			break;
	}
}

void UCharacterComponent::SetComponentDecrease(eComponentCategory component, float value)
{
	switch (component)
	{
		case eComponentHealth:
			fComponentHealth -= value;
			break;
		case eComponentStamina:
			fComponentStamina -= value;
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

