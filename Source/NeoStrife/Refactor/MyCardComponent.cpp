// Fill out your copyright notice in the Description page of Project Settings.


#include "../Refactor/MyCardComponent.h"
#include "../Library/LibraryCard.h"
#include <InputActionValue.h>

// Sets default values for this component's properties
UMyCardComponent::UMyCardComponent()
{
	_lengthCard = 5;
}

void UMyCardComponent::AddCard(FCardComponents card)
{
	if (_ownCards.Num() > _lengthCard) return;

	for (auto& temp : _ownCards)
	{
		if (temp.card_name == card.card_name)
		{
			temp.card_durability += card.card_durability;
			OnActionCard.Execute(_ownCards, LineAttack);
			return;
		}
	}
	
	_ownCards.Add(card);
	OnActionCard.Execute(_ownCards, LineAttack);
}

void UMyCardComponent::SwapCard(const FInputActionValue& value)
{
	int dir = (int)value.Get<float>();

	int count = _ownCards.Num();
	if (count == 0) return;
	int positions = abs(dir);
	positions = positions % count;
	TArray<FCardComponents> tempArray;
	tempArray.SetNum(count);

	switch (dir)
	{
	case -1:
		for (int i = 0; i < count - positions; ++i)
			tempArray[i] = _ownCards[positions + i];

		for (int i = count - positions; i < count; ++i)
			tempArray[i] = _ownCards[i - (count - positions)];
		break;
	case 1:
		for (int i = 0; i < positions; ++i)
			tempArray[i] = _ownCards[count - positions + i];

		for (int i = positions; i < count; ++i)
			tempArray[i] = _ownCards[i - positions];
		break;
	default:
		break;
	}

	_ownCards = tempArray;
	OnActionCard.Execute(_ownCards, LineAttack);
}