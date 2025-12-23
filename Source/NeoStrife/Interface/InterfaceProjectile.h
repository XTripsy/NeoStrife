// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "NiagaraSystem.h"
#include "InterfaceProjectile.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInterfaceProjectile : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class NEOSTRIFE_API IInterfaceProjectile
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void IActivate(FVector start_location, FVector hit_location, FVector hit_normal, bool bIsHited, 
		UNiagaraSystem* niagara_trail, UNiagaraSystem* niagara_impact) {};
};
