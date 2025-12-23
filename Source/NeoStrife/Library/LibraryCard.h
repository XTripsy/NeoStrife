// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <functional>
#include "PaperFlipbook.h"
#include "../Components/CharacterComponent.h"
#include "../Interface/InterfaceDamage.h"
#include "../Damage/BaseDamageType.h"
#include "NiagaraSystem.h"
#include "LibraryCard.generated.h"

class IInterfaceHUD;

#define ECC_Projectile ECC_GameTraceChannel7

#define SingleTrace 1
#define MultiTrace 8

enum eCardCategory
{
	eCardAbilityHealth,
	eCardAbilityDamage,
	eCardAbilitySpeed,
	eCardAbilityStamina,
	eCardWeaponMele,
	eCardWeaponGun
};

UENUM(BlueprintType)
enum class eCardType : uint8
{
	eCardNone             UMETA(DisplayName = "None"),
	eCardAbilityHealth    UMETA(DisplayName = "CardAbilityHealth"),
	eCardAbilityDamage    UMETA(DisplayName = "CardAbilityDamage"),
	eCardAbilitySpeed     UMETA(DisplayName = "CardAbilitySpeed"),
	eCardAbilityStamina   UMETA(DisplayName = "CardAbilityStamina"),
	eCardWeaponMele       UMETA(DisplayName = "CardWeaponMele"),
	eCardWeaponPistol     UMETA(DisplayName = "CardWeaponPistol"),
	eCardWeaponRifle      UMETA(DisplayName = "CardWeaponRifle"),
	eCardWeaponShotgun    UMETA(DisplayName = "CardWeaponShotgun"),
	eCardWeaponSniper     UMETA(DisplayName = "CardWeaponSniper"),
	eCardMax              UMETA(DisplayName = "Max")
};

UENUM(BlueprintType)
enum class eCardAttackType
{
	eAttackOnce UMETA(DisplayName = "AttackOnce"),
	eAttackContinues UMETA(DisplayName = "AttackContinues")
};

USTRUCT(BlueprintType)
struct FCardComponents
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString card_name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	eCardType card_type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	eCardAttackType card_attack_type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* card_card;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPaperFlipbook* card_flipbook_effect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraSystem* card_niagara_trail;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraSystem* card_niagara_impact;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class UBaseDamageType> card_damage_type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 card_durability;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float card_attack_rate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float card_damage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float card_range;

	FCardComponents()
		:card_name("nama untuk kartu"),
		card_type(eCardType::eCardNone),
		card_attack_type(eCardAttackType::eAttackOnce),
		card_card(nullptr),
		card_flipbook_effect(nullptr),
		card_niagara_trail(nullptr),
		card_niagara_impact(nullptr),
		card_damage_type(nullptr),
		card_durability(0),
		card_attack_rate(0),
		card_damage(0),
		card_range(0)
	{}
};

class NEOSTRIFE_API LibraryCard
{
//protected:
public:
	static bool LibraryCardCheck(UWorld* world, FCardComponents card);
	static void LibraryCardUse(UWorld* world, FCardComponents card);
	static bool LibraryCardDeflect(UWorld* world, FCardComponents card, UCharacterComponent* component);

private:
	static void CardAbilityUse(FCardComponents card, eCardCategory category, UWorld* world, int type_trace, FVector2D recoil_rage);

private:
	FTimerHandle TimerDeflect;
};
