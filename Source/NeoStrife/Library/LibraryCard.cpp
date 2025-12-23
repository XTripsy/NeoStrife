// Fill out your copyright notice in the Description page of Project Settings.


#include "../Library/LibraryCard.h"
#include "../Library/LibraryFunction.h"
#include "../Interface/InterfaceGameMode.h"
#include "GameFramework/GameModeBase.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

bool LibraryCard::LibraryCardCheck(UWorld* world, FCardComponents card)
{
	switch (card.card_type)
	{
		case eCardType::eCardWeaponMele:
			return false;
			break;
		case eCardType::eCardWeaponPistol:
			return true;
			break;
		case eCardType::eCardWeaponRifle:
			return true;
			break;
		case eCardType::eCardWeaponShotgun:
			return true;
			break;
		case eCardType::eCardWeaponSniper:
			return true;
			break;
		default:
			return false;
			break;
	}
}

void LibraryCard::LibraryCardUse(UWorld* world, FCardComponents card)
{
	switch (card.card_type)
	{
		case eCardType::eCardNone:
			break;
		case eCardType::eCardAbilityHealth:
			CardAbilityUse(card, eCardCategory::eCardAbilityHealth, world, SingleTrace, FVector2D::Zero());
			break;
		case eCardType::eCardAbilityDamage:
			CardAbilityUse(card, eCardCategory::eCardAbilityDamage, world, SingleTrace, FVector2D::Zero());
			break;
		case eCardType::eCardAbilitySpeed:
			CardAbilityUse(card, eCardCategory::eCardAbilitySpeed, world, SingleTrace, FVector2D::Zero());
			break;
		case eCardType::eCardAbilityStamina:
			CardAbilityUse(card, eCardCategory::eCardAbilityStamina, world, SingleTrace, FVector2D::Zero());
			break;
		case eCardType::eCardWeaponMele:
			CardAbilityUse(card, eCardCategory::eCardWeaponMele, world, SingleTrace, FVector2D::Zero());
			break;
		case eCardType::eCardWeaponPistol:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world, SingleTrace, FVector2D(150, 150));
			break;
		case eCardType::eCardWeaponRifle:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world, SingleTrace, FVector2D(200, 200));
			break;
		case eCardType::eCardWeaponShotgun:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world, MultiTrace, FVector2D(300, 300));
			break;
		case eCardType::eCardWeaponSniper:
			CardAbilityUse(card, eCardCategory::eCardWeaponGun, world, SingleTrace, FVector2D(25, 25));
			break;
		case eCardType::eCardMax:
			break;
		default:
			break;
	}
}

bool LibraryCard::LibraryCardDeflect(UWorld* world, FCardComponents card, UCharacterComponent* component)
{
	bool value;

	if (card.card_type != eCardType::eCardWeaponMele) return false;

	AActor* pawn = UGameplayStatics::GetPlayerPawn(world, 0);
	FVector start_mele = pawn->GetActorLocation();
	FVector end_mele = pawn->GetActorForwardVector() * 30 + start_mele;

	LibraryFunction::LibraryCapsuleTraceByChannel(world, start_mele, end_mele, 58, 95, ECC_Projectile, pawn, false,
		[&](FHitResult hit)
		{
			if (component->GetComponentCategory(eComponentStamina) <= 0)
			{
				value = false;
				return;
			}

			hit.GetActor()->Destroy();
			value = true;
		},
		[&]() 
		{
			value = false;
		}
	);

	return value;
}

void LibraryCard::CardAbilityUse(FCardComponents card, eCardCategory category, UWorld* world, int type_trace, FVector2D recoil_rage)
{
	IInterfaceGameMode* InterfaceGameMode = Cast<IInterfaceGameMode>(world->GetAuthGameMode());

	AActor* pawn = UGameplayStatics::GetPlayerPawn(world, 0);
	UCameraComponent* camera = UGameplayStatics::GetPlayerPawn(world, 0)->FindComponentByClass<UCameraComponent>();
	UCharacterComponent* character_component = UGameplayStatics::GetPlayerPawn(world, 0)->FindComponentByClass<UCharacterComponent>();

	FVector start_mele = pawn->GetActorLocation();
	FVector end_mele = pawn->GetActorForwardVector() * 150 + start_mele;

	FVector start_gun = camera->GetComponentLocation();
	FVector end_gun = camera->GetForwardVector() * card.card_range + start_gun;

	switch (category)
	{
		case eCardAbilityHealth:
			character_component->SetComponentIncrease(eComponentHealth, card.card_damage);
			break;
		case eCardAbilityStamina:
			character_component->SetComponentIncrease(eComponentStamina, card.card_damage);
			break;
		case eCardWeaponMele:
			LibraryFunction::LibraryCapsuleTraceByChannel(world, start_mele, end_mele, 40, 80, ECollisionChannel::ECC_Visibility, pawn, false,
				[&](FHitResult hit)
				{
					UE_LOG(LogTemp, Warning, TEXT("Sword"));
				},
				[&]() {}
			);
			break;
		case eCardWeaponGun:
			for (int i = 0; i < type_trace; i++)
			{
				float x = FMath::RandRange(-recoil_rage.X, recoil_rage.X);
				float y = FMath::RandRange(-recoil_rage.Y, recoil_rage.Y);
				end_gun += camera->GetUpVector() * y + camera->GetRightVector() * x;

				LibraryFunction::LibraryLineTraceByChannel(world, start_gun, end_gun, ECollisionChannel::ECC_Visibility, pawn, false,
					[&](FHitResult hit)
					{
						InterfaceGameMode->ISpawnProjectile(start_gun + pawn->GetActorRightVector() * 50 + pawn->GetActorUpVector() * -20 + camera->GetForwardVector() * -400, 
							hit.ImpactPoint, hit.ImpactNormal, hit.bBlockingHit, card.card_niagara_trail, card.card_niagara_impact);
						UGameplayStatics::ApplyDamage(hit.GetActor(), card.card_damage, nullptr, pawn, card.card_damage_type);
					},
					[&]() 
					{
						InterfaceGameMode->ISpawnProjectile(start_gun + pawn->GetActorRightVector() * 50 + pawn->GetActorUpVector() * -20, end_gun, 
							FVector::Zero(), false, card.card_niagara_trail, card.card_niagara_impact);
					}
				);
			}
			break;
		default:
			break;
	}
}
