// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Library/LibraryCard.h"
#include "DataCard.generated.h"

/**
 * 
 */
//UCLASS()
UCLASS(BlueprintType, Blueprintable)
class NEOSTRIFE_API UDataCard : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	FCardComponents CardComponents;
};
