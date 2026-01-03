// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "../Interface/InterfaceHUD.h"
#include "MyHUD.generated.h"

#define ECC_Enemy ECC_GameTraceChannel6

class UWidget;
class UUserWidget;
class UMyStaminaComponentHUD;
class UMyMovementComponentHUD;
class UMyHealthComponentHUD;
class UMyCardComponentHUD;
class UMyCrosshairComponentHUD;
class UMyProfileComponentHUD;

UCLASS()
class NEOSTRIFE_API AMyHUD : public AHUD, public IInterfaceHUD
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyStaminaComponentHUD* staminaComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyMovementComponentHUD* movementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyHealthComponentHUD* healthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyCardComponentHUD* cardComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyCrosshairComponentHUD* crosshairComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UMyProfileComponentHUD* profileComponent;

private:
	UPROPERTY()
	UUserWidget* _widgetCharacter = nullptr;
	UPROPERTY()
	UWidget* _widgetFloating = nullptr;

private:
	AMyHUD();
	virtual void BeginPlay() override;

public:
	virtual void IFloatingPanelHUD(float yPos, float angle, FVector2D scale) override;
	virtual void IDisplayingCardHUD(TArray<FCardComponents> cards, int condition) override;
	virtual void IDisplayingHealthHUD(int total_health, int type) override;
	virtual void IDisplayingStaminaHUD(float value) override;
	virtual void IChangeMovementDisplayHUD(int movement_type) override;
	virtual void IChangeCrosshairHUD(int index) override;
};
