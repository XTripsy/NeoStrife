// Copyright Epic Games, Inc. All Rights Reserved.

#include "NeoStrifeGameMode.h"
#include "NeoStrifeCharacter.h"
#include "NeoStrifePlayerController.h"
#include "NeoStrifeHUD.h"
#include "UObject/ConstructorHelpers.h"

ANeoStrifeGameMode::ANeoStrifeGameMode()
	: Super()
{
	DefaultPawnClass = ANeoStrifeCharacter::StaticClass();

	PlayerControllerClass = ANeoStrifePlayerController::StaticClass();

	HUDClass = ANeoStrifeHUD::StaticClass();

	GameSessionClass = nullptr;
	ReplaySpectatorPlayerControllerClass = nullptr;
	ServerStatReplicator = nullptr;

	static ConstructorHelpers::FObjectFinder<UDataCard>ability_library_1(TEXT("/Game/Card/DataCard/DA_CardGun_AK47"));
	static ConstructorHelpers::FObjectFinder<UDataCard>ability_library_2(TEXT("/Game/Card/DataCard/DA_CardMele_Karambit"));
	static ConstructorHelpers::FObjectFinder<UDataCard>ability_library_3(TEXT("/Game/Card/DataCard/DA_CardAbility_Health"));
	CardAbilityLibrary.Add(ability_library_1.Object);
	CardAbilityLibrary.Add(ability_library_2.Object);
	CardAbilityLibrary.Add(ability_library_3.Object);

}
