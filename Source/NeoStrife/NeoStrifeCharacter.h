// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Logging/LogMacros.h"
#include "Interface/InterfaceControlled.h"
#include "Interface/InterfaceCharacter.h"
#include "Interface/InterfaceHUD.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include <functional>
#include "DBTweenFloat.h"
#include "DBTweenVector3D.h"
#include "Library/LibraryFunction.h"
#include "Library/LibraryCard.h"
#include "Components/SplineComponent.h"
#include "Components/CharacterComponent.h"
#include "CableComponent.h"
#include <vector>
#include "NeoStrifeCharacter.generated.h"

#define ECC_Hook ECC_GameTraceChannel1

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

enum eMovementMode
{
	eNone,
	eWalk,
	eFalling,
	eWallRun,
	eSlide,
	eDash,
	eZipline,
	eHook
};

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class ANeoStrifeCharacter : public ACharacter, public LibraryFunction, public LibraryCard,public IInterfaceControlled, public IInterfaceCharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UCharacterComponent* CharacterComponent;

public:
	ANeoStrifeCharacter();

protected:
	// default virtual

	virtual void BeginPlay();
	virtual void Tick(float DeltaTime) override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual void OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode) override;

private:
	// function movement

	void WallStepDown();
	void WallRun();
	void OnWallRunProcess(FHitResult hit);
	void UnWallRunProcess();
	void WallRunJump();
	UFUNCTION()
	void BindWallRunCamera(float value);
	UFUNCTION()
	void BindCameraPOV(float value);

	void Slide();
	void Sliding();
	void SlideEnd();
	void SlideCantStand();
	void SlideReverse();
	UFUNCTION()
	void BindSlideOnce(float value);
	UFUNCTION()
	void BindSlideEndOnce(float value);
	UFUNCTION()
	void BindSlideVelocityUpdate(float value);
	UFUNCTION()
	void BindSlideCameraUpdate(float value);
	UFUNCTION()
	void BindSlideEndUpdate(float value);

	UFUNCTION()
	void BindDash(float value);

	void Zipline();
	void OnZiplineProcess(FHitResult hit);
	void UnZiplineProcess();
	UFUNCTION()
	void BindZiplinePositionUpdate(FVector value);

	bool Vaulting();
	void ThicknessVaulting();
	void HeightVaulting(FVector start, FVector end);
	void WidthVaulting(FVector start, FVector end);
	UFUNCTION()
	void BindLaunchVaulting(FVector value);
	UFUNCTION()
	void BindVaultingVelocityUpdate(float value);

	UFUNCTION()
	void BindHookVelocity(FVector value);

	void Hook();

private:
	// function weapon


public:
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; };

private:
	// variable interface

	IInterfaceHUD* InterfaceHUD;

private:
	// variable movement

	eMovementMode eCurrentMovementMode;

	UDBTweenFloat* TweenCameraPOV;
	UDBTweenFloat* TweenWallRunCamera;
	UDBTweenFloat* TweenSlideVelocity;
	UDBTweenFloat* TweenSlideCamera;
	UDBTweenFloat* TweenSlideEnd;
	UDBTweenFloat* TweenDashVelocity;
	UDBTweenVector3D* TweenZiplinePosition;
	UDBTweenFloat* TweenVaultingVelocity;
	UDBTweenVector3D* TweenHookVelocity;

	bool bDoOnceWallRun;
	float fDirectionWallRun, fDirectionWallRunCamera, fSpeedWallRun;

	FVector vDirectionSlide, vDirectionForwardSlide;
	float fSpeedSlide;
	bool bIsCanStandSlide = true, bIsCanForwardSlide = true, bIsReverseSlide, bIsSliding, bIsCanJumpSliding;

	USplineComponent* uZipline;
	int8 iDirectionZipline, iPointsZipline;
	float fSpeedZipline, fLengthZipline;
	bool bDoOnceZipline;

	FVector vDirectionVaulting, vDirectionLaunchVaulting, vDirectionLandedVaulting;
	float fHeightVaulting;
	bool bIsCanVaulting;

private:
	// variable weapon

	std::vector<FCardComponents> lOwnCard;
	int8 iLengthCard, iIndexOwnCard, iIndexSwitchCard;
	
	// variable weapon hook
	FVector vLocationHook, vRightInputHook, vDirectionUpHook;
	bool bIsCanHook;
	float fDistanceHook;

public:
	//InterfaceControlled

	virtual void IMove(const FInputActionValue& Value) override;
	virtual void ILook(const FInputActionValue& Value) override;
	virtual void IJump() override;
	virtual void IAttack() override;
	virtual void ISwitch(const FInputActionValue& Value) override;
	virtual void ISlide() override;
	virtual void IDash() override;
	virtual void IKick() override;
	virtual void IThrow() override;
	virtual void IHook() override;

	//InterfaceCharacter
	virtual void IAddCard(FCardComponents card) override;
};

