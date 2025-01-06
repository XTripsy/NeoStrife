// Copyright Epic Games, Inc. All Rights Reserved.

#include "NeoStrifeGameMode.h"
#include "NeoStrifeCharacter.h"
#include "NeoStrifePlayerController.h"
#include "NeoStrifeHUD.h"
#include "UObject/ConstructorHelpers.h"

ANeoStrifeGameMode::ANeoStrifeGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	/*static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPerson/Blueprints/BP_FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;*/

	//static UClass* player_pawn = ANeoStrifeCharacter::StaticClass();
	DefaultPawnClass = ANeoStrifeCharacter::StaticClass();//player_pawn;

	//static UClass* player_controller = ANeoStrifePlayerController::StaticClass();
	PlayerControllerClass = ANeoStrifePlayerController::StaticClass();//player_controller;

	HUDClass = ANeoStrifeHUD::StaticClass();


	//PlayerStateClass = nullptr;
	//GameStateClass = nullptr;
	GameSessionClass = nullptr;
	ReplaySpectatorPlayerControllerClass = nullptr;
	ServerStatReplicator = nullptr;

}
