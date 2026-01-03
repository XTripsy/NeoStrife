// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyCardComponentHUD.generated.h"

class UImage;
class UTextBlock;
class UCanvasPanel;
class UCurveFloat;
class UDBTweenWidget;
struct FCardComponents;

// delegate crosshair
DECLARE_DELEGATE_OneParam(FOnCrosshairChanged, int);

// delegate profile
DECLARE_DELEGATE_OneParam(FOnProfileChanged, int);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyCardComponentHUD : public UActorComponent
{
	GENERATED_BODY()

private:
	TArray<UImage*> _widgetCardsTexture;
	UPROPERTY()
	UTextBlock* _widgetCardsTextDurability;
	UPROPERTY()
	UDBTweenWidget* _tweenAttacking;
	UPROPERTY()		
	UDBTweenWidget* _tweenTextAttacking;
	UPROPERTY()
	UCurveFloat* _curveTweenAttacking;

public:
	FOnCrosshairChanged OnCrosshairChanged;
	FOnProfileChanged OnProfileChanged;

public:	
	UMyCardComponentHUD();
	void Init(UCanvasPanel* widget);
	void DisplayingCard(TArray<FCardComponents> cards, int condition);
};
