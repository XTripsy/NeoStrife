// Fill out your copyright notice in the Description page of Project Settings.


#include "../Library/LibraryCard.h"
#include "../Library/LibraryFunction.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

bool LibraryCard::LibraryCardCheck(FCardComponents card)
{
	switch (card.card_type)
	{
		case eCardType::eCardWeaponMele:
			return false;
			break;
		case eCardType::eCardWeaponGun:
			return true;
			break;
		default:
			return false;
			break;
	}
}

void LibraryCard::LibraryCardUse(FCardComponents card, UWorld* world)
{
	switch (card.card_type)
	{
		case eCardType::eCardNone:
			break;
		case eCardType::eCardAbilityHealth:
			CardAbilityUse(card, eCardCategory::eCardAbilityHealth, world);
			break;
		case eCardType::eCardAbilityDamage:
			CardAbilityUse(card, eCardCategory::eCardAbilityDamage, world);
			break;
		case eCardType::eCardAbilitySpeed:
			CardAbilityUse(card, eCardCategory::eCardAbilitySpeed, world);
			break;
		case eCardType::eCardAbilityStamina:
			CardAbilityUse(card, eCardCategory::eCardAbilityStamina, world);
			break;
		case eCardType::eCardWeaponMele:
			CardAbilityUse(card, eCardCategory::eCardWeaponMele, world);
			break;
		case eCardType::eCardWeaponGun:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world);
			break;
		case eCardType::eCardMax:
			break;
		default:
			break;
	}
}

void LibraryCard::LibraryPunchAttack(UWorld* world)
{
	AActor* pawn = UGameplayStatics::GetPlayerPawn(world, 0);
	FVector start = pawn->GetActorLocation();
	FVector end = pawn->GetActorForwardVector() * 50 + start;
	float radius = 40;

	LibraryFunction::LibraryCapsuleTraceByChannel(world, start, end, radius, 80, ECollisionChannel::ECC_Visibility, pawn, true,
		[&](FHitResult hit)
		{
			UE_LOG(LogTemp, Warning, TEXT("Punch"));
		},
		[this]() { }
	);
}

void LibraryCard::CardAbilityUse(FCardComponents card, eCardCategory category, UWorld* world)
{
	AActor* pawn = UGameplayStatics::GetPlayerPawn(world, 0);
	UCameraComponent* camera = UGameplayStatics::GetPlayerPawn(world, 0)->FindComponentByClass<UCameraComponent>();
	UCharacterComponent* character_component = UGameplayStatics::GetPlayerPawn(world, 0)->FindComponentByClass<UCharacterComponent>();

	FVector start = camera->GetComponentLocation();
	FVector end = camera->GetForwardVector() * card.card_range + start;

	switch (category)
	{
		case eCardAbilityHealth:
			character_component->SetComponentIncrease(eComponentHealth, card.card_damage);
			break;
		case eCardAbilityStamina:
			character_component->SetComponentIncrease(eComponentStamina, card.card_damage);
			break;
		case eCardWeaponMele:
			break;
		case eCardWeaponGun:
			LibraryFunction::LibraryLineTraceByChannel(world, start, end, ECollisionChannel::ECC_Visibility, pawn, true,
				[&](FHitResult hit)
				{
					UGameplayStatics::ApplyDamage(hit.GetActor(), card.card_damage, nullptr, pawn, card.card_damage_type);
				},
				[this]() { }
			);
			break;
		default:
			break;
	}
}
