// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyMovementComponentHUD.generated.h"

class UTexture2D;
class UImage;
class UCanvasPanel;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyMovementComponentHUD : public UActorComponent
{
	GENERATED_BODY()

private:
	TArray<UTexture2D*> _movements;
	UImage* _widgetCharacterMovementDisplay;

public:	
	UMyMovementComponentHUD();
	void Init(UCanvasPanel* widget);
	void DisplayingMovement(int index);
};
