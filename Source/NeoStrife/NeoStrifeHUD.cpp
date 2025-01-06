// Fill out your copyright notice in the Description page of Project Settings.


#include "NeoStrifeHUD.h"
#include "Blueprint/WidgetTree.h"
#include "Blueprint/UserWidget.h"

ANeoStrifeHUD::ANeoStrifeHUD()
{

}

void ANeoStrifeHUD::BeginPlay()
{
	Super::BeginPlay();

	WidgetClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/WBP_Character.WBP_Character_C")));
	WidgetCharacter = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);
	WidgetCharacter->AddToViewport();

	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("FirstCard"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[0]));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_1"))));
	WidgetCharacterCardsTextName.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardName_1"))));
	WidgetCharacterCardsTextDurability.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardDurability_1"))));

	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("SecondCard"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[1]));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_2"))));
	WidgetCharacterCardsTextName.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardName_2"))));
	WidgetCharacterCardsTextDurability.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardDurability_2"))));

	OverlayWidget[0]->SetVisibility(ESlateVisibility::Hidden);
	OverlayWidget[1]->SetVisibility(ESlateVisibility::Hidden);
}

void ANeoStrifeHUD::VisibilityCard(ESlateVisibility condition, int length)
{
	OverlayWidget[0]->SetVisibility(condition);

	if (length < 2)
		return;

	OverlayWidget[1]->SetVisibility(condition);
}

void ANeoStrifeHUD::IChangeCardHUD(std::vector<FCardComponents> card, int selected)
{
	if (card.empty())
	{
		VisibilityCard(ESlateVisibility::Hidden, 2);
		return;
	}

	FSlateBrush brush;

	brush.SetResourceObject(card[selected].card_card);
	WidgetCharacterCardsTexture[0]->SetBrush(brush);
	WidgetCharacterCardsTextName[0]->SetText(FText::FromString(card[selected].card_name));
	WidgetCharacterCardsTextDurability[0]->SetText(FText::FromString(FString::FromInt(card[selected].card_durability)));

	if (card.size() < 2)
	{
		VisibilityCard(ESlateVisibility::Hidden, 2);
		VisibilityCard(ESlateVisibility::Visible, 1);
		return;
	}

	selected = (selected + 1) % card.size();

	brush.SetResourceObject(card[selected].card_card);
	WidgetCharacterCardsTexture[1]->SetBrush(brush);
	WidgetCharacterCardsTextName[1]->SetText(FText::FromString(card[selected].card_name));
	WidgetCharacterCardsTextDurability[1]->SetText(FText::FromString(FString::FromInt(card[selected].card_durability)));

	VisibilityCard(ESlateVisibility::Visible, 2);
}
