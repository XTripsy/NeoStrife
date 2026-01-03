// Fill out your copyright notice in the Description page of Project Settings.


#include "../ComponentsHUD/MyCardComponentHUD.h"
#include "../Library/LibraryCard.h"
#include <Engine/Engine.h>
#include <Blueprint/WidgetTree.h>
#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Widgets/Layout/SConstraintCanvas.h>
#include <Components/Widget.h>
#include <Components/Image.h>
#include <Components/TextBlock.h>
#include <Curves/CurveFloat.h>
#include <DBTweenWidget.h>

// Sets default values for this component's properties
UMyCardComponentHUD::UMyCardComponentHUD()
{
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_card_attacking(TEXT("/Game/Curve/cFloat_TweenCardAttacking"));
	_curveTweenAttacking = curve_tween_card_attacking.Object;
}

void UMyCardComponentHUD::Init(UCanvasPanel* widget)
{
	UClass* cardClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Card.WCBP_Card_C")));
	UUserWidget* cardHUD = CreateWidget<UUserWidget>(GetWorld(), cardClass);
	UCanvasPanelSlot* slot = widget->AddChildToCanvas(cardHUD);
	slot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
	slot->SetAlignment(FVector2D(0.0f, 0.0f));
	slot->SetPosition(FVector2D(0.0f, 0.0f));
	slot->SetSize(FVector2D(0.0f, 0.0f));

	_widgetCardsTexture.Add(Cast<UImage>(cardHUD->WidgetTree->FindWidget(FName("CardTexture_1"))));
	_widgetCardsTexture.Add(Cast<UImage>(cardHUD->WidgetTree->FindWidget(FName("CardTexture_2"))));
	_widgetCardsTexture.Add(Cast<UImage>(cardHUD->WidgetTree->FindWidget(FName("CardTexture_3"))));
	_widgetCardsTexture.Add(Cast<UImage>(cardHUD->WidgetTree->FindWidget(FName("CardTexture_4"))));
	_widgetCardsTexture.Add(Cast<UImage>(cardHUD->WidgetTree->FindWidget(FName("CardTexture_5"))));

	_widgetCardsTextDurability = Cast<UTextBlock>(cardHUD->WidgetTree->FindWidget(FName("CardDurabilityText")));

	for (size_t i = 0; i < _widgetCardsTexture.Num(); i++)
	{
		_widgetCardsTexture[i]->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UMyCardComponentHUD::DisplayingCard(TArray<FCardComponents> cards, int condition)
{
	FSlateBrush brush;

	if (cards.Num() == 0)
	{
		_widgetCardsTextDurability->SetText(FText::FromString(""));
		OnProfileChanged.Execute(-1);
		OnCrosshairChanged.Execute(-1);

		for (int i = 0; i < 5; i++)
		{
			_widgetCardsTexture[i]->SetVisibility(ESlateVisibility::Hidden);
		}
		return;
	}

	if (cards[0].card_type == eCardType::eCardWeaponPistol || cards[0].card_type == eCardType::eCardWeaponRifle ||
		cards[0].card_type == eCardType::eCardWeaponShotgun || cards[0].card_type == eCardType::eCardWeaponSniper)
		OnCrosshairChanged.Execute(0);
	else if (cards[0].card_type == eCardType::eCardWeaponMele)
		OnCrosshairChanged.Execute((condition)? 3 : 1);
	else
		OnCrosshairChanged.Execute(2);

	OnProfileChanged.Execute(cards.Num());

	_widgetCardsTextDurability->SetText(FText::AsNumber(cards[0].card_durability));

	_tweenAttacking->DBTweenReset("CardAttacking");
	_tweenTextAttacking->DBTweenReset("CardTextAttacking");

	_tweenAttacking = UDBTweenWidget::DOLocalScaleByCurve("CardAttacking", .15f, _widgetCardsTexture[0], FVector2D(1.1f, 1.1f), _curveTweenAttacking, false);
	_tweenTextAttacking = UDBTweenWidget::DOLocalScaleByCurve("CardTextAttacking", .2f, _widgetCardsTextDurability, FVector2D(1.1f, 1.1f), _curveTweenAttacking, false);

	for (int i = 0; i < 5; i++)
	{
		if (i > cards.Num() - 1)
			_widgetCardsTexture[i]->SetVisibility(ESlateVisibility::Hidden);
		else
		{
			brush.SetResourceObject(cards[i].card_card);
			_widgetCardsTexture[i]->SetBrush(brush);
			_widgetCardsTexture[i]->SetVisibility(ESlateVisibility::Visible);
		}
	}
}
