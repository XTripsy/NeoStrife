// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../Components/CharacterComponent.h"
#include "LibraryCard.generated.h"

enum eCardCategory
{
	eCardAbility,
	eCardWeaponMele,
	eCardWeaponGun
};

UENUM(BlueprintType)
enum class eCardType : uint8
{
	eCardNone          UMETA(DisplayName = "None"),
	eCardAbilityHeath  UMETA(DisplayName = "CardAbilityHealth"),
	eCardAbilityDamage UMETA(DisplayName = "CardAbilityDamage"),
	eCardAbilitySpeed  UMETA(DisplayName = "CardAbilitySpeed"),
	eCardWeaponMele    UMETA(DisplayName = "CardWeaponMele"),
	eCardWeaponGun     UMETA(DisplayName = "CardWeaponGun"),
	eCardWeaponHook    UMETA(DisplayName = "CardWeaponHook"),
	eCardMax           UMETA(DisplayName = "Max")
};

UENUM(BlueprintType)
enum class eCardLevel : uint8
{
	eCardNone  UMETA(DisplayName = "None"),
	eCardDudce UMETA(DisplayName = "CardDudce"),
	eCardBladz UMETA(DisplayName = "CardBladz"),
	eCardZexx  UMETA(DisplayName = "CardZexx"),
	eCardAce   UMETA(DisplayName = "CardAce"),
	eCardMax   UMETA(DisplayName = "Max")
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
	eCardLevel card_level;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* card_card;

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
		card_level(eCardLevel::eCardNone),
		card_card(nullptr),
		card_durability(0),
		card_attack_rate(0),
		card_damage(0),
		card_range(0)
	{}
};

class NEOSTRIFE_API LibraryCard
{
protected:
	void LibraryCardUse(FCardComponents card, UWorld* world);

private:
	void CardAbilityUse(FCardComponents card, eCardCategory category, UWorld* world);
};
