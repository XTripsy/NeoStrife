// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include <Slate/WidgetTransform.h>
//#include <Curves/CurveFloat.h>
//#include <DBTweenWidget.h>
//#include <DBTweenFloat.h>
#include "MyProfileComponentHUD.generated.h"

class UCanvasPanel;
class UImage;
class UCurveFloat;
class UDBTweenWidget;
class UDBTweenFloat;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyProfileComponentHUD : public UActorComponent
{
	GENERATED_BODY()

private:
	FWidgetTransform _profileTrasform;
	UPROPERTY()
	UImage* _widgetProfile;
	UPROPERTY()
	UCurveFloat* _curveTweenUpdate;
	UPROPERTY()
	UDBTweenFloat* _tweenProfileTrasform;
	UPROPERTY()
	UDBTweenWidget* _tweenProfileDamaged;

private:
	UFUNCTION()
	void _BindProfileTrasformUpdate(float value);
	void _ProfileChange(int index);
	void _ProfileDamage();

public:
	UMyProfileComponentHUD();
	void Init(UCanvasPanel* widget);
		
};
