// Copyright Epic Games, Inc. All Rights Reserved.

#include "NeoStrifeGameMode.h"
#include "NeoStrifeCharacter.h"
#include "NeoStrifePlayerController.h"
#include "NeoStrifeHUD.h"
#include "Interface/InterfaceProjectile.h"
#include "UObject/ConstructorHelpers.h"
#include "Refactor/MyCharacter.h"
#include "Refactor/MyPlayerController.h"
#include "Refactor/MyHUD.h"

ANeoStrifeGameMode::ANeoStrifeGameMode()
	: Super()
{
	/*DefaultPawnClass = ANeoStrifeCharacter::StaticClass();

	PlayerControllerClass = ANeoStrifePlayerController::StaticClass();

	HUDClass = ANeoStrifeHUD::StaticClass();*/

	DefaultPawnClass = AMyCharacter::StaticClass();
	PlayerControllerClass = AMyPlayerController::StaticClass();
	HUDClass = AMyHUD::StaticClass();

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

void ANeoStrifeGameMode::BeginPlay()
{
	Super::BeginPlay();

	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]() 
		{
			for (int i = 0; i < 20; i++)
			{
				PoolProjectile.Add(GetWorld()->SpawnActor<AProjectile>(AProjectile::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, FActorSpawnParameters()));
			}
		}, 1.0f, false);
}

void ANeoStrifeGameMode::ISpawnProjectile(FVector start_location, FVector hit_location, FVector hit_normal, bool bIsHited,
	UNiagaraSystem* niagara_trail, UNiagaraSystem* niagara_impact)
{
	if (IInterfaceProjectile* interface = Cast<IInterfaceProjectile>(PoolProjectile[0])) 
		interface->IActivate(start_location, hit_location, hit_normal, bIsHited, niagara_trail, niagara_impact);

	PoolProjectile.RemoveAt(0);
}
