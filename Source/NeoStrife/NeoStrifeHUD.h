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
#include "Components/ProgressBar.h"
#include "Rendering/SlateRenderTransform.h"
#include "Interface/InterfaceHUD.h"
#include "Library/LibraryCard.h"
#include "Library/LibraryFunction.h"
#include "Curves/CurveFloat.h"
#include "DBTweenFloat.h"
#include "DBTweenWidget.h"
#include "NeoStrifeHUD.generated.h"

#define ECC_Enemy ECC_GameTraceChannel6

class UMyStaminaComponentHUD;

UCLASS()
class NEOSTRIFE_API ANeoStrifeHUD : public AHUD, public IInterfaceHUD
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyStaminaComponentHUD* staminaComponent;

public:
	ANeoStrifeHUD();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Widget")
	UClass* WidgetClass = nullptr;
	UClass* WidgetBlipClass = nullptr;

	UPROPERTY()
	UUserWidget* WidgetCharacter;

	UPROPERTY()
	UUserWidget* WidgetBlip;

	UWidget* WidgetCharacterFloatingPanel;
	UCanvasPanel* WidgetCharacterRadarPanel;
	UImage* WidgetCharacterCrosshairLine;
	UImage* WidgetCharacterCrosshair;
	UWidget* WidgetCharacterDisable;
	UImage* WidgetCharacterProfile;
	UImage* WidgetCharacterMovementDisplay;
	UImage* WidgetCharacterSplash;
	UImage* WidgetCharacterAttackEffect;
	UImage* WidgetCharacterMuzzleFlash;
	TArray<UImage*> WidgetCharacterCardsTexture;
	UTextBlock* WidgetCharacterCardsTextDurability;
	TArray<UWidget*> WidgetCharacterHealths;
	TArray<UImage*> WidgetCharacterBloodSplatter;
	UProgressBar* WidgetCharacterStamina;

	TArray<UTexture2D*> Crosshairs;
	TArray<UTexture2D*> CrosshairsLine;
	TArray<UTexture2D*> Movements;
	TArray<UTexture2D*> AttackEffects;

	UTextBlock* WidgetCharacterTimer;

private:
	FWidgetTransform ProfileTrasform;
	UDBTweenFloat* TweenBloodSplatter;
	UDBTweenFloat* TweenProfileTrasform;
	UDBTweenWidget* TweenCrosshairLine;
	UDBTweenWidget* TweenSplash;
	UDBTweenWidget* TweenAttackEffect;
	UDBTweenWidget* TweenAttackEffectRotation;
	UDBTweenWidget* TweenMuzzleFlash;
	UDBTweenWidget* TweenHealth_1;
	UDBTweenWidget* TweenHealth_2;
	UDBTweenWidget* TweenHealth_3;
	/*UDBTweenWidget* TweenHealth_4;
	UDBTweenWidget* TweenHealth_5;*/
	UDBTweenWidget* TweenStamina;
	UDBTweenWidget* TweenProfileDamaged;
	UDBTweenWidget* TweenCardAttacking;
	UDBTweenWidget* TweenCardTextAttacking;
	UDBTweenWidget* TweenCardDisable;

	UCurveFloat* CurveTweenCardAttacking;
	UCurveFloat* CurveTweenHealthShow;
	UCurveFloat* CurveTweenHealthHide;
	UCurveFloat* CurveTweenSplashHideShow;
	UCurveFloat* CurveTweenAttackEffectHideShow;
	UCurveFloat* CurveTweenAttackEffectRotation;

	UFUNCTION()
	void BindBloodSplatterUpdate(float value);

	UFUNCTION()
	void BindProfileTrasformUpdate(float value);

private:
	AActor* APlayer;
	FTimerHandle RadarTimer;
	TArray<AActor*> AEnemy;
	TArray<UUserWidget*> WidgetEnemy;

	float RadarRadius = 2050.0f;

	void Radar();
	FVector2D CalculateEnemyPosition(AActor* actor);

private:
	void HealthDecrease(int total);
	void HealthIncrease(int total);


public:
	// interface Hud

	virtual void IDisplayingCardHUD(TArray<FCardComponents> cards, int condition) override;
	virtual void IDisplayingHealthHUD(int total_health, int type) override;
	virtual void IDisplayingStaminaHUD(float value) override;
	virtual void IDisplayDisableCardHUD(bool value) override;
	virtual void IDisplayingSplashHUD() override;
	virtual void IDisplayingAttackEffectHUD(eCardType card_type, int condition) override;
	virtual void IChangeCrosshairHUD(int crosshair_type) override;
	virtual void IChangeMovementDisplayHUD(int movement_type) override;
	virtual void IFloatingPanelHUD(float yPos, float angle, FVector2D scale) override;
	
};
