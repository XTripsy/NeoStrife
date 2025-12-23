// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InterfaceControlled.generated.h"

struct FInputActionValue;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInterfaceControlled : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class NEOSTRIFE_API IInterfaceControlled
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void IMove(const FInputActionValue& Value) {};
	virtual void ILook(const FInputActionValue& Value) {};
	virtual void IJump() {};
	virtual void IAttack() {};
	virtual void IUnAttack() {};
	virtual void ISwitch(const FInputActionValue& Value) {};
	virtual void ICardGacha() {};
	virtual void IDeflect() {};
	virtual void IUnDeflect() {};
	virtual void ISlide() {};
	virtual void IDash() {};
	virtual void IKick() {};
	virtual void IThrow() {};
	virtual void IHook() {};
	virtual void IUnHook() {};
};
