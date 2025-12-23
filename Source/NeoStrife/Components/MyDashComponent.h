// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DBTweenFloat.h"
#include "MyDashComponent.generated.h"

class UCharacterComponent;
struct FTimerHandle;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyDashComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMyDashComponent();

private:
	UFUNCTION()
	void BindDash(float value);
	UFUNCTION()
	void BindEndDash(float value);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Dash(UCharacterComponent* character, FTimerHandle timer);

private:
	float fSpeedDash;
	UDBTweenFloat* TweenDashVelocity;

};
