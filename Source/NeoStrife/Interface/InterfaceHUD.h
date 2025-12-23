// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "../Library/LibraryCard.h"
#include "vector"
#include "InterfaceHUD.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInterfaceHUD : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class NEOSTRIFE_API IInterfaceHUD
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void IDisplayingCardHUD(std::vector<FCardComponents> cards, int condition) {};
	virtual void IDisplayingHealthHUD(int total_health, int type) {};
	virtual void IDisplayDisableCardHUD(bool value) {};
	virtual void IDisplayingStaminaHUD(float value) {};
	virtual void IDisplayingSplashHUD() {};
	virtual void IDisplayingAttackEffectHUD(eCardType card_type, int condition) {};
	virtual void IChangeCrosshairHUD(int crosshair_type) {};
	virtual void IChangeMovementDisplayHUD(int movement_type) {};
	virtual void IFloatingPanelHUD(float yPos, float angle, FVector2D scale) {};
};
