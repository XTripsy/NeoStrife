// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interface/InterfaceGameMode.h"
#include "DataCard.h"
#include "Projectile.h"
#include "NiagaraSystem.h"
#include "NeoStrifeGameMode.generated.h"

UCLASS(minimalapi)
class ANeoStrifeGameMode : public AGameModeBase, public IInterfaceGameMode
{
	GENERATED_BODY()

public:
	ANeoStrifeGameMode();

private:
	TArray<UDataCard*> CardAbilityLibrary;
	TArray<UObject*> PoolProjectile;

protected:
	virtual void BeginPlay() override;

public:
	virtual UDataCard* IGetCardAbilityLibrary(int index) const { return CardAbilityLibrary[index]; }
	virtual int IGetCardLibraryLength() const { return CardAbilityLibrary.Num(); }
	virtual void IAddProjectile(AProjectile* projectile) { PoolProjectile.Add(projectile); };
	virtual void ISpawnProjectile(FVector start_location, FVector hit_location, FVector hit_normal, bool bIsHited,
		UNiagaraSystem* niagara_trail, UNiagaraSystem* niagara_impact) override;

};