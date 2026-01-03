// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <CoreMinimal.h>
#include <GameFramework/Character.h>
#include <GameFramework/CharacterMovementComponent.h>
#include "../Interface/MyPawnInterface.h"
#include "../Interface/InterfaceCharacter.h"
#include "MyCharacter.generated.h"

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

class UCharacterComponent;
class UCameraComponent;
class AController;
class AActor;
struct FDamageEvent;
class UMyPlayerStateComponent;
class UMyPresentationComponent;
class UMyMovementComponent;
class UMyLookComponent;
class UMyJumpComponent;
class UMyDashComponent;
class UMyCardComponent;

UENUM(BlueprintType)
enum class eMyMovementMode : uint8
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

UCLASS()
class NEOSTRIFE_API AMyCharacter : public ACharacter, public IMyPawnInterface, public IInterfaceCharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCharacterComponent* characterComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* firstPersonCameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyPlayerStateComponent* playerStateComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyPresentationComponent* presentationComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyMovementComponent* movementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyLookComponent* lookComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyJumpComponent* jumpComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyDashComponent* dashComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Component, meta = (AllowPrivateAccess = "true"))
	UMyCardComponent* cardComponent;

public:
	eMyMovementMode ECurrentMovementMode;

public:
	AMyCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual void OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, class AActor* DamageCauser) override;

public:
	virtual void InputValue(const FInputActionValue& value, EPlayerTypeAction typeAction) override;
	virtual void IAddCard(FCardComponents card) override;
};
