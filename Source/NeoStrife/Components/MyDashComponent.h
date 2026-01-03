// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DBTweenFloat.h"
#include "MyDashComponent.generated.h"

struct FInputActionValue;
struct FTimerHandle;
class UCharacterComponent;
class UCharacterMovementComponent;
enum class eMyMovementMode : uint8;

// delegate stamina
DECLARE_DELEGATE_OneParam(FOnUpdateStaminaChanged, float);
DECLARE_DELEGATE_RetVal(float, FOnGetStaminaChanged);

// delegate action line
DECLARE_DELEGATE_OneParam(FOnActionLineChanged, float);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyDashComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	UDBTweenFloat* _tweenDashVelocity;
	FTimerHandle _timerIncreaseStamina;

	UCharacterMovementComponent* _characterMovementComponent;
	FWeightedBlendables* _PPBlendables;
	eMyMovementMode* _movementMode;

public:
	float SpeedDash = 0.0f;

	// delegate stamina
	FOnUpdateStaminaChanged OnUpdateStamina;
	FOnGetStaminaChanged OnGetStamina;

	// delegate action line
	FOnActionLineChanged OnActionLineChanged;

private:
	UFUNCTION()
	void StartDash(float value);
	UFUNCTION()
	void EndDash(float value);
	void UpdateStamina();

public:
	UMyDashComponent();
	void Init(UCharacterMovementComponent* moveComp, eMyMovementMode* movementMode);
	void Dash(const FInputActionValue& value);
};
