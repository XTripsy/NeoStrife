// Fill out your copyright notice in the Description page of Project Settings.


#include "../Library/LibraryCard.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

void LibraryCard::LibraryCardUse(FCardComponents card, UWorld* world)
{
	switch (card.card_type)
	{
		case eCardType::eCardNone:
			break;
		case eCardType::eCardAbilityHeath:
			CardAbilityUse(card, eCardCategory::eCardAbility, world);
			break;
		case eCardType::eCardAbilityDamage:
			CardAbilityUse(card, eCardCategory::eCardAbility, world);
			break;
		case eCardType::eCardAbilitySpeed:
			CardAbilityUse(card, eCardCategory::eCardAbility, world);
			break;
		case eCardType::eCardWeaponMele:
			CardAbilityUse(card, eCardCategory::eCardWeaponMele, world);
			break;
		case eCardType::eCardWeaponGun:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world);
			break;
		case eCardType::eCardWeaponHook:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world);
			break;
		case eCardType::eCardMax:
			break;
		default:
			break;
	}
}

void LibraryCard::CardAbilityUse(FCardComponents card, eCardCategory category, UWorld* world)
{
	UCharacterComponent* character_component = UGameplayStatics::GetPlayerPawn(world, 0)->FindComponentByClass<UCharacterComponent>();

	switch (category)
	{
		case eCardAbility:
			character_component->SetComponentIncrease(eComponentHealth, card.card_damage);
			break;
		case eCardWeaponMele:
			break;
		case eCardWeaponGun:
			break;
		default:
			break;
	}
}
