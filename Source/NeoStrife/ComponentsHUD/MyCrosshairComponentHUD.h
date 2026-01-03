// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyCrosshairComponentHUD.generated.h"

class UTexture2D;
class UImage;
class UCanvasPanel;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyCrosshairComponentHUD : public UActorComponent
{
	GENERATED_BODY()

private:
	TArray<UTexture2D*> _crosshairs;
	TArray<UTexture2D*> _crosshairsLine;
	UPROPERTY()
	UImage* _widgetCrosshairLine;
	UPROPERTY()
	UImage* _widgetCrosshair;

public:	
	UMyCrosshairComponentHUD();
	void Init(UCanvasPanel* widget);
	void ChangeCrosshair(int type);

private:
	void _ChangeCrosshairCard(int type);
};
