// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"
#include "TimerManager.h"
#include <functional>
#include <vector>
#include "DrawDebugHelpers.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Logging/LogMacros.h"
#include "Interface/InterfaceControlled.h"
#include "Interface/InterfaceCharacter.h"
#include "Interface/InterfaceHUD.h"
#include "Interface/InterfaceDamage.h"
#include "Interface/InterfaceGameMode.h"
#include "Components/SplineComponent.h"
#include "Components/CharacterComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Damage/BaseDamageType.h"
#include "DBTweenFloat.h"
#include "DBTweenVector3D.h"
#include "CableComponent.h"
#include "PaperFlipbookComponent.h"
#include "PaperFlipbook.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NeoStrifeCharacter.generated.h"

#define ECC_Hook ECC_GameTraceChannel1
#define ECC_WallRun ECC_GameTraceChannel2
#define ECC_Sliding ECC_GameTraceChannel3
#define ECC_Zipline ECC_GameTraceChannel4
#define ECC_Vaulting ECC_GameTraceChannel5

#define DefaultCrosshair 0
#define HookCrosshair 1

#define LineAttack 0
#define LineDeflect 1

#define Movement_Idle 0
#define Movement_Walk 1
#define Movement_Falling 2
#define Movement_Jump 3
#define Movement_WallRun 4
#define Movement_Slide 5
#define Movement_Hook 6
#define Movement_Vaulting 7
#define Movement_Zipline 8
#define Movement_Dash 9

#define IncreaseHealth 0
#define DecreaseHealth 1

#define AttackCondition 0
#define DeflectCondition 1

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class ANeoStrifeCharacter : public ACharacter, public IInterfaceControlled, public IInterfaceCharacter
{
	enum eeMovementMode
	{
		eNone,
		eWalk,
		eFalling,
		eWallRun,
		eSlide,
		eDash,
		eZipline,
		eHook,
		eVaulting
	};

	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = SceneCapture, meta = (AllowPrivateAccess = "true"))
	USceneCaptureComponent2D* SceneCaptureComponent2D;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Paper2D, meta = (AllowPrivateAccess = "true"))
	UPaperFlipbookComponent* PaperFlipbookComponent;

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
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, class AActor* DamageCauser) override;

private:
	// function avoid

	void DisplayingMovementEffect(float y_pos, float angle, FVector2D scale, int movement_type);

	// function movement

	void WallRun();
	void OnWallRunProcess(FHitResult hit);
	void UnWallRunProcess();
	void WallRunJump();
	UFUNCTION()
	void BindWallRunCamera(float value);
	UFUNCTION()
	void BindCameraPOV(float value);

	void SlideCondition();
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
	UFUNCTION()
	void BindEndDash(float value);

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
	UFUNCTION()
	void BindHookPositionUpdate(FVector value);

	void Hook();

	UFUNCTION()
	void BindBlendablesUpdate(float value);

private:
	// card

	void SwapCard(int condition);

private:
	// health

	UFUNCTION()
	void BindBloodSplatterEndCamera(float value);

private:
	// function weapon


public:
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; };

private:
	// variable interface

	IInterfaceHUD* InterfaceHUD;
	IInterfaceGameMode* InterfaceGameMode;

private:
	// variable material
	class UMaterialInterface* PPMaterialActionLine;
	FWeightedBlendables* PPBlendables;

	// variable movement

	eeMovementMode eCurrentMovementMode;

	UDBTweenFloat* TweenPostProcess;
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

	float DeltaValue = 0;

	float fSpeedDash;

	bool bDoOnceHook;

private:
	// variable stamina
	FTimerHandle TimerIncreaseStamina;

	// variable CC
	bool bIsDisableCard;

	// variable punch
	float fPunchRate = .8f;

	// variable card
	std::vector<FCardComponents> lOwnCard;
	//TArray<FCardComponents*> lOwnCard;
	FTimerHandle TimerFireRate;
	bool bIsFiring, bIsCanFiring = true, bIsDeflecting;
	int8 iLengthCard;

	// variable hook
	FVector vLocationHook, vRightInputHook, vDirectionUpHook, vDirectionForwardHook;
	bool bIsCanHook;
	float fDistanceHook;

public:
	//InterfaceControlled

	virtual void IMove(const FInputActionValue& Value) override;
	virtual void ILook(const FInputActionValue& Value) override;
	virtual void IJump() override;
	virtual void IAttack() override;
	virtual void IUnAttack() override;
	virtual void ISwitch(const FInputActionValue& Value) override;
	virtual void IDeflect() override;
	virtual void IUnDeflect() override;
	virtual void ICardGacha() override;
	virtual void ISlide() override;
	virtual void IDash() override;
	virtual void IKick() override;
	virtual void IThrow() override;
	virtual void IHook() override;
	virtual void IUnHook() override;

	//InterfaceCharacter
	virtual void IAddCard(FCardComponents card) override;
};

