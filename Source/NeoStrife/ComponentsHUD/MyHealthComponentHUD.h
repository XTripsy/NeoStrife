// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyHealthComponentHUD.generated.h"

class UWidget;
class UImage;
class UCanvasPanel;
class UCurveFloat;
class UDBTweenWidget;
class UDBTweenFloat;

// delegate profile
DECLARE_DELEGATE(FOnProfileDamage);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyHealthComponentHUD : public UActorComponent
{
	GENERATED_BODY()

private:
	TArray<UWidget*> _healthsWidget;
	TArray<UImage*> _bloodSplatterWidget;

	UPROPERTY()
	UCurveFloat* _curveTweenUpdate;
	UPROPERTY()
	UCurveFloat* _curveTweenShow;
	UPROPERTY()
	UCurveFloat* _curveTweenHide;

	UPROPERTY()
	UDBTweenWidget* _tweenHealth_1;
	UPROPERTY()
	UDBTweenWidget* _tweenHealth_2;
	UPROPERTY()
	UDBTweenWidget* _tweenHealth_3;

	UPROPERTY()
	UDBTweenFloat* _tweenBloodSplatter;

public:
	FOnProfileDamage OnProfileDamage;

private:
	UFUNCTION()
	void _BindBloodSplatterUpdate(float value);

public:	
	UMyHealthComponentHUD();
	void Init(UCanvasPanel* widgetFloating, UCanvasPanel* widgetMain);
	void HealthIncrease(int health);
	void HealthDecrease(int health);
};
