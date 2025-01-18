// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/Widget.h"
#include "Components/TextBlock.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/CanvasPanel.h"
#include "Rendering/SlateRenderTransform.h"
#include "Interface/InterfaceHUD.h"
#include "Library/LibraryCard.h"
#include "DBTweenFloat.h"
#include "NeoStrifeHUD.generated.h"

UCLASS()
class NEOSTRIFE_API ANeoStrifeHUD : public AHUD, public IInterfaceHUD
{
	GENERATED_BODY()

public:
	ANeoStrifeHUD();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Widget")
	UClass* WidgetClass = nullptr;

	UPROPERTY()
	UUserWidget* WidgetCharacter;
	UWidget* WidgetCharacterFloatingPanel;
	UImage* WidgetCharacterCrosshair;
	UImage* WidgetCharacterMovementDisplay;
	TArray<UWidget*> OverlayWidget;
	TArray<UOverlay*> WidgetCharacterCards;
	TArray<UImage*> WidgetCharacterCardsTexture;
	TArray<UImage*> WidgetCharacterHealths;
	UImage* WidgetCharacterBloodSplatter;

	TArray<UTexture2D*> Crosshairs;
	TArray<UTexture2D*> Movements;

	TArray<UTextBlock*> WidgetCharacterCardsTextDurability;
	TArray<UTextBlock*> WidgetCharacterCardsTextName;

	UTextBlock* WidgetCharacterTimer;

private:
	UDBTweenFloat* TweenBloodSplatter;

	UFUNCTION()
	void BindBloodSplatterUpdate(float value);


public:
	// interface Hud

	virtual void IDisplayingCardHUD(std::vector<FCardComponents> cards) override;
	virtual void IDisplayingHealthHUD(int total_health) override;
	virtual void IChangeCrosshair(int crosshair_type) override;
	virtual void IChangeMovementDisplay(int movement_type) override;
	virtual void IFloatingPanel(float yPos, float angle, FVector2D scale) override;
	
};
