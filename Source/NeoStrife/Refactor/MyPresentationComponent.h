// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <CoreMinimal.h>
#include <Engine/Engine.h>
#include <Components/ActorComponent.h>
#include <Materials/Material.h>
#include <Materials/MaterialInstanceDynamic.h>
#include "MyPresentationComponent.generated.h"

class UMaterialInterface;
class UCameraComponent;
class UCharacterMovementComponent;
class IInterfaceHUD;
enum class eMyMovementMode : uint8;
struct FCardComponents;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyPresentationComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	IInterfaceHUD* _InterfaceHUD;
	float _DeltaValue;
	float* _speedDash = nullptr;
	eMyMovementMode* _movementMode;
	FWeightedBlendables* _PPBlendables = nullptr;
	UPROPERTY()
	UMaterialInterface* _PPMaterialActionLine = nullptr;
	UPROPERTY()
	UCameraComponent* _FirstPersonCameraComponent;
	UPROPERTY()
	UCharacterMovementComponent* _MovementComponent;

public:	
	UMyPresentationComponent();
	void Init(UCameraComponent* CameraComponent, UCharacterMovementComponent* MovementComponent, eMyMovementMode* movementEnum);
	void ChangeCrosshair(int index);

private:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void _ActionLineChanged(float value);
	void _DisplayingCard(TArray<FCardComponents> cards, int condition);
	void _DisplayingMovementEffect(float y_pos, float angle, FVector2D scale, int movement_type);
	void _DisplayingHealth(int health, int type);
	void _DisplayingStamina(float value);
};
