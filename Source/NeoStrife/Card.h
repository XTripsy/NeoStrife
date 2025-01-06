// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/InterfaceCharacter.h"
#include "Library/LibraryCard.h"
#include "DataCard.h"
#include "Card.generated.h"

UCLASS()
class NEOSTRIFE_API ACard : public AActor
{
	GENERATED_BODY()

public:
	ACard();
	virtual ~ACard();
	virtual void BeginPlay() override;

private:
	USceneComponent* DefaultSceneRoot;
	UStaticMeshComponent* CardMesh;
	UMaterialInstanceDynamic* DynamicMaterialInstance;
	class USphereComponent* SphereCollision;
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CardComponents")
	UDataCard* Card;

};
