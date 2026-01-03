// Fill out your copyright notice in the Description page of Project Settings.


#include "../ComponentsHUD/MyStaminaComponentHUD.h"
#include <Blueprint/WidgetTree.h>
#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Components/Widget.h>
#include <Components/ProgressBar.h>
#include <Widgets/Layout/SConstraintCanvas.h>
#include <DBTweenWidget.h>
#include <Curves/CurveFloat.h>

// Sets default values for this component's properties
UMyStaminaComponentHUD::UMyStaminaComponentHUD()
{
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_update(TEXT("/Game/Curve/cFloat_TweenCardAttacking"));
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_show(TEXT("/Game/Curve/cFloat_TweenHealthShow"));
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_hide(TEXT("/Game/Curve/cFloat_TweenHealthHide"));
	_curveTweenUpdate = curve_update.Object;
	_curveTweenShow = curve_show.Object;
	_curveTweenHide = curve_hide.Object;
}

void UMyStaminaComponentHUD::Init(UCanvasPanel* widget)
{
	UClass* staminaClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Stamina.WCBP_Stamina_C")));
	UUserWidget* staminaHUD = CreateWidget<UUserWidget>(GetWorld(), staminaClass);
	UCanvasPanelSlot* slot = widget->AddChildToCanvas(staminaHUD);
	slot->SetAnchors(FAnchors(.5f, .5f, .5f, .5f));
	slot->SetAlignment(FVector2D(0.5f, 0.0f));
	slot->SetPosition(FVector2D(-75.0f, 0.0f));
	slot->SetSize(FVector2D(150.0f, 40.0f));

	_widgetCharacterStamina = Cast<UProgressBar>(staminaHUD->WidgetTree->FindWidget(FName("Stamina")));
}

void UMyStaminaComponentHUD::DisplayingStamina(float value)
{
	if (!_widgetCharacterStamina) return;

	_widgetCharacterStamina->SetPercent(value);

	if (value >= .99f && _widgetCharacterStamina->RenderTransform.Scale != FVector2D::Zero())
	{
		_tweenStamina = UDBTweenWidget::DOLocalScaleByCurve("Stamina", .15f, _widgetCharacterStamina, FVector2D(0, 0), _curveTweenHide, false);
		return;
	}

	if (value < .99f && _widgetCharacterStamina->RenderTransform.Scale == FVector2D::Zero())
	{
		_tweenStamina = UDBTweenWidget::DOLocalScaleByCurve("Stamina", .15f, _widgetCharacterStamina, FVector2D(1, 1), _curveTweenShow, false);
		return;
	}

	_tweenStamina = UDBTweenWidget::DOLocalScaleByCurve("Stamina", .15f, _widgetCharacterStamina, FVector2D(1.1, 1.1), _curveTweenUpdate, false);
}
