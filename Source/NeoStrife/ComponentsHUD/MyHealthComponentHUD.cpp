// Fill out your copyright notice in the Description page of Project Settings.


#include "../ComponentsHUD/MyHealthComponentHUD.h"
#include <Blueprint/WidgetTree.h>
#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Components/Widget.h>
#include <Components/Image.h>
#include <Curves/CurveFloat.h>
#include <DBTweenWidget.h>
#include <DBTweenFloat.h>

// Sets default values for this component's properties
UMyHealthComponentHUD::UMyHealthComponentHUD()
{
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_update(TEXT("/Game/Curve/cFloat_TweenCardAttacking"));
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_show(TEXT("/Game/Curve/cFloat_TweenHealthShow"));
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_hide(TEXT("/Game/Curve/cFloat_TweenHealthHide"));
	_curveTweenUpdate = curve_tween_update.Object;
	_curveTweenShow = curve_tween_show.Object;
	_curveTweenHide = curve_tween_hide.Object;
}

void UMyHealthComponentHUD::Init(UCanvasPanel* widgetFloating, UCanvasPanel* widgetMain)
{
	UClass* healthClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Health.WCBP_Health_C")));
	UUserWidget* healthHUD = CreateWidget<UUserWidget>(GetWorld(), healthClass);
	UCanvasPanelSlot* slot = widgetFloating->AddChildToCanvas(healthHUD);
	slot->SetAnchors(FAnchors(.5f, .5f, .5f, .5f));
	slot->SetAlignment(FVector2D(0.0f, 0.0f));
	slot->SetPosition(FVector2D(0.0f, 0.0f));
	slot->SetSize(FVector2D(0.0f, 0.0f));

	UClass* bloodClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Blood.WCBP_Blood_C")));
	UUserWidget* bloodHUD = CreateWidget<UUserWidget>(GetWorld(), bloodClass);
	slot = widgetMain->AddChildToCanvas(bloodHUD);
	slot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
	slot->SetAlignment(FVector2D(0.0f, 0.0f));
	slot->SetPosition(FVector2D(0.0f, 0.0f));
	slot->SetSize(FVector2D(0.0f, 0.0f));

	_healthsWidget.Add(Cast<UWidget>(healthHUD->WidgetTree->FindWidget(FName("Health_3"))));
	_healthsWidget.Add(Cast<UWidget>(healthHUD->WidgetTree->FindWidget(FName("Health_2"))));
	_healthsWidget.Add(Cast<UWidget>(healthHUD->WidgetTree->FindWidget(FName("Health_1"))));

	_bloodSplatterWidget.Add(Cast<UImage>(bloodHUD->WidgetTree->FindWidget(FName("BloodSplatter"))));
	_bloodSplatterWidget.Add(Cast<UImage>(bloodHUD->WidgetTree->FindWidget(FName("Blood"))));
	_bloodSplatterWidget[0]->SetOpacity(0);
	_bloodSplatterWidget[1]->SetOpacity(0);
}

void UMyHealthComponentHUD::HealthIncrease(int health)
{
	OnProfileDamage.Execute();

	switch (health)
	{
	case 1:
		_tweenHealth_1 = UDBTweenWidget::DOLocalScaleByCurve("Health_Show_1", .15f, _healthsWidget[0], FVector2D(1.0f, 1.0f), _curveTweenShow, false);
		break;
	case 2:
		_bloodSplatterWidget[1]->SetOpacity(0);
		_tweenHealth_2 = UDBTweenWidget::DOLocalScaleByCurve("Health_Show_2", .15f, _healthsWidget[1], FVector2D(1.0f, 1.0f), _curveTweenShow, false);
		break;
	case 3:
		_tweenHealth_3 = UDBTweenWidget::DOLocalScaleByCurve("Health_Show_3", .15f, _healthsWidget[2], FVector2D(1.0f, 1.0f), _curveTweenShow, false);
		break;
	default:
		break;
	}
}

void UMyHealthComponentHUD::HealthDecrease(int health)
{
	OnProfileDamage.Execute();

	switch (health)
	{
	case 0:
		_bloodSplatterWidget[0]->SetOpacity(1);
		_tweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
		_tweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &UMyHealthComponentHUD::_BindBloodSplatterUpdate);
		_tweenHealth_1 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_1", .15f, _healthsWidget[0], FVector2D(0, 0), _curveTweenHide, false);
		break;
	case 1:
		_bloodSplatterWidget[0]->SetOpacity(1);
		_tweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
		_tweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &UMyHealthComponentHUD::_BindBloodSplatterUpdate);
		_bloodSplatterWidget[1]->SetOpacity(1);
		_tweenHealth_2 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_2", .15f, _healthsWidget[1], FVector2D(0, 0), _curveTweenHide, false);
		_tweenHealth_3 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_3", .15f, _healthsWidget[2], FVector2D(0, 0), _curveTweenHide, false);
		break;
	case 2:
		_bloodSplatterWidget[0]->SetOpacity(1);
		_tweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
		_tweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &UMyHealthComponentHUD::_BindBloodSplatterUpdate);
		_tweenHealth_3 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_3", .15f, _healthsWidget[2], FVector2D(0, 0), _curveTweenHide, false);
		break;
	case 3:
		_bloodSplatterWidget[0]->SetOpacity(1);
		_tweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
		_tweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &UMyHealthComponentHUD::_BindBloodSplatterUpdate);
		break;
	default:
		break;
	}
}

void UMyHealthComponentHUD::_BindBloodSplatterUpdate(float value)
{
	_bloodSplatterWidget[0]->SetOpacity(value);
}
