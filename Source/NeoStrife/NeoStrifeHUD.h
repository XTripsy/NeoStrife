// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/Widget.h"
#include "Components/TextBlock.h"
#include "Interface/InterfaceHUD.h"
#include "Library/LibraryCard.h"
#include "NeoStrifeHUD.generated.h"

UCLASS()
class NEOSTRIFE_API ANeoStrifeHUD : public AHUD, public IInterfaceHUD
{
	GENERATED_BODY()

public:
	ANeoStrifeHUD();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Widget")
	UClass* WidgetClass = nullptr;

	UPROPERTY()
	UUserWidget* WidgetCharacter;
	TArray<UWidget*> OverlayWidget;
	TArray<UOverlay*> WidgetCharacterCards;
	TArray<UImage*> WidgetCharacterCardsTexture;
	TArray<UTextBlock*> WidgetCharacterCardsTextDurability;
	TArray<UTextBlock*> WidgetCharacterCardsTextName;

private:
	void VisibilityCard(ESlateVisibility condition, int length);

public:
	// interface Hud

	virtual void IChangeCardHUD(std::vector<FCardComponents> card, int selected) override;
	
};
