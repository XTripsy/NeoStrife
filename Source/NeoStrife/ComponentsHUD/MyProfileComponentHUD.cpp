// Fill out your copyright notice in the Description page of Project Settings.


#include "../ComponentsHUD/MyProfileComponentHUD.h"
#include "../ComponentsHUD/MyCardComponentHUD.h"
#include "../ComponentsHUD/MyHealthComponentHUD.h"
#include <Engine/Engine.h>
#include <Blueprint/WidgetTree.h>
#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Widgets/Layout/SConstraintCanvas.h>
#include <Rendering/SlateRenderTransform.h>
#include <Components/Widget.h>
#include <Components/Image.h>
#include <Curves/CurveFloat.h>
#include <DBTweenWidget.h>
#include <DBTweenFloat.h>

// Sets default values for this component's properties
UMyProfileComponentHUD::UMyProfileComponentHUD()
{
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_update(TEXT("/Game/Curve/cFloat_TweenCardAttacking"));
	_curveTweenUpdate = curve_tween_update.Object;

	_profileTrasform.Translation = FVector2D(0.0f, 250.0f);
	_profileTrasform.Scale = FVector2D(1.0f, 1.0f);
	_profileTrasform.Shear = FVector2D::Zero();
	_profileTrasform.Angle = 0;
}

void UMyProfileComponentHUD::Init(UCanvasPanel* widget)
{
	UClass* profileClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Profile.WCBP_Profile_C")));
	UUserWidget* profileHUD = CreateWidget<UUserWidget>(GetWorld(), profileClass);
	UCanvasPanelSlot* slot = widget->AddChildToCanvas(profileHUD);
	slot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
	slot->SetAlignment(FVector2D(0.0f, 0.0f));
	slot->SetPosition(FVector2D(0.0f, 0.0f));
	slot->SetSize(FVector2D(0.0f, 0.0f));

	_widgetProfile = Cast<UImage>(profileHUD->WidgetTree->FindWidget(FName("Profile")));

	UMyCardComponentHUD* cardComp = GetOwner()->FindComponentByClass<UMyCardComponentHUD>();
	if (cardComp)
		cardComp->OnProfileChanged.BindUObject(this, &UMyProfileComponentHUD::_ProfileChange);

	UMyHealthComponentHUD* healthComp = GetOwner()->FindComponentByClass<UMyHealthComponentHUD>();
	if (healthComp)
		healthComp->OnProfileDamage.BindUObject(this, &UMyProfileComponentHUD::_ProfileDamage);
}

void UMyProfileComponentHUD::_BindProfileTrasformUpdate(float value)
{
	_profileTrasform.Translation = FVector2D(0.0f, value);
	_widgetProfile->SetRenderTransform(_profileTrasform);
}

void UMyProfileComponentHUD::_ProfileChange(int index)
{
	float value = 250.0f;

	if (index == -1)
	{
		_tweenProfileTrasform = UDBTweenFloat::DOFloat("TweenProfileTrasform", .1f, _profileTrasform.Translation.Y, value, EaseType::OutBack, false);
		_tweenProfileTrasform->OnUpdate.AddUniqueDynamic(this, &UMyProfileComponentHUD::_BindProfileTrasformUpdate);
		return;
	}

	if (index <= 2)
		value = 50.0f;
	else if (index <= 4)
		value = -45.0f;
	else if (index == 5)
		value = -70.0f;

	_tweenProfileTrasform = UDBTweenFloat::DOFloat("TweenProfileTrasform", .1f, _profileTrasform.Translation.Y, value, EaseType::OutBack, false);
	_tweenProfileTrasform->OnUpdate.AddUniqueDynamic(this, &UMyProfileComponentHUD::_BindProfileTrasformUpdate);
}

void UMyProfileComponentHUD::_ProfileDamage()
{
	_tweenProfileDamaged = UDBTweenWidget::DOLocalScaleByCurve("Tween_Profile", .15f, _widgetProfile, FVector2D(1.1, 1.1), _curveTweenUpdate, false);
}
