// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "../DataCard.h"
#include "../Projectile.h"
#include "NiagaraSystem.h"
#include "InterfaceGameMode.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInterfaceGameMode : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class NEOSTRIFE_API IInterfaceGameMode
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual UDataCard* IGetCardAbilityLibrary(int index) const = 0;
	virtual int IGetCardLibraryLength() const = 0;
	virtual void IAddProjectile(AProjectile* projectile) {};
	virtual void ISpawnProjectile(FVector start_location, FVector hit_location, FVector hit_normal, bool bIsHited,
		UNiagaraSystem* niagara_trail, UNiagaraSystem* niagara_impact) {};
};
