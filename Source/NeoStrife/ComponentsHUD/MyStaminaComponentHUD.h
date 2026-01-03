// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyStaminaComponentHUD.generated.h"

class UCanvasPanel;
class UProgressBar;
class UDBTweenWidget;
class UCurveFloat;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyStaminaComponentHUD : public UActorComponent
{
	GENERATED_BODY()

private:
	UPROPERTY()
	UProgressBar* _widgetCharacterStamina;
	UPROPERTY()
	UDBTweenWidget* _tweenStamina;
	UPROPERTY()
	UCurveFloat* _curveTweenUpdate;
	UPROPERTY()
	UCurveFloat* _curveTweenShow;
	UPROPERTY()
	UCurveFloat* _curveTweenHide;

public:
	UMyStaminaComponentHUD();
	void Init(UCanvasPanel* widget);
	void DisplayingStamina(float value);
};
