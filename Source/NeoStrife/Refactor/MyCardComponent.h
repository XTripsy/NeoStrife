// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyCardComponent.generated.h"

struct FCardComponents;
struct FInputActionValue;

#define LineAttack 0
#define LineDeflect 1

// delegate card
DECLARE_DELEGATE_TwoParams(FOnActionCard, TArray<FCardComponents>, int);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyCardComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	UPROPERTY()
	TArray<FCardComponents> _ownCards;
	FTimerHandle _timerFireRate;
	bool _bIsFiring, _bIsCanFiring = true, _bIsDeflecting;
	int8 _lengthCard;

public:
	FOnActionCard OnActionCard;

public:	
	UMyCardComponent();
	void AddCard(FCardComponents card);
	void SwapCard(const FInputActionValue& value);
};
