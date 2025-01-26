// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interface/InterfaceGameMode.h"
#include "DataCard.h"
#include "NeoStrifeGameMode.generated.h"

UCLASS(minimalapi)
class ANeoStrifeGameMode : public AGameModeBase, public IInterfaceGameMode
{
	GENERATED_BODY()

public:
	ANeoStrifeGameMode();

private:
	TArray<UDataCard*> CardAbilityLibrary;

public:
	virtual UDataCard* IGetCardAbilityLibrary(int index) const { return CardAbilityLibrary[index]; }
	virtual int IGetCardLibraryLength() const { return CardAbilityLibrary.Num(); }

};