// Fill out your copyright notice in the Description page of Project Settings.


#include "../Refactor/MyPresentationComponent.h"
#include "../Refactor/MyCharacter.h"
#include "../Refactor/MyCardComponent.h"
#include "../Components/MyDashComponent.h"
#include "../Components/CharacterComponent.h"
#include "../Library/LibraryCard.h"
#include "../Interface/InterfaceHUD.h"
#include <Camera/CameraComponent.h>
#include <GameFramework/CharacterMovementComponent.h>
#include <GameFramework/HUD.h>
#include <Kismet/GameplayStatics.h>
#include <Kismet/KismetSystemLibrary.h>

UMyPresentationComponent::UMyPresentationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> material_action_line(TEXT("/Game/PostProcess/PP_ActionLine"));
	_PPMaterialActionLine = material_action_line.Object;
}

void UMyPresentationComponent::Init(UCameraComponent* CameraComponent, UCharacterMovementComponent* MovementComponent, eMyMovementMode* movementEnum)
{
	_FirstPersonCameraComponent = CameraComponent;
	_MovementComponent = MovementComponent;
	_movementMode = movementEnum;
}

void UMyPresentationComponent::ChangeCrosshair(int index)
{
	_InterfaceHUD->IChangeCrosshairHUD(index);
}

void UMyPresentationComponent::BeginPlay()
{
	Super::BeginPlay();

	_InterfaceHUD = Cast<IInterfaceHUD>(UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetHUD());

	// add post processing array
	UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(_PPMaterialActionLine, this);
	_FirstPersonCameraComponent->PostProcessSettings.AddBlendable(DynamicMaterial, 0.0f);

	_PPMaterialActionLine = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/PostProcess/PP_RunLine"));
	DynamicMaterial = UMaterialInstanceDynamic::Create(_PPMaterialActionLine, this);
	_FirstPersonCameraComponent->PostProcessSettings.AddBlendable(DynamicMaterial, 0.0f);
	// end add post processing array

	_PPBlendables = &_FirstPersonCameraComponent->PostProcessSettings.WeightedBlendables;

	UMyDashComponent* dashComp = GetOwner()->FindComponentByClass<UMyDashComponent>();
	if (dashComp)
	{
		dashComp->OnActionLineChanged.BindUObject(this, &UMyPresentationComponent::_ActionLineChanged);
		_speedDash = &dashComp->SpeedDash;
	}

	UCharacterComponent* charComp = GetOwner()->FindComponentByClass<UCharacterComponent>();
	if (charComp)
	{
		charComp->OnStaminaChange.BindUObject(this, &UMyPresentationComponent::_DisplayingStamina);
		charComp->OnHealthChange.BindUObject(this, &UMyPresentationComponent::_DisplayingHealth);
	}

	UMyCardComponent* cardComp = GetOwner()->FindComponentByClass<UMyCardComponent>();
	if (cardComp)
		cardComp->OnActionCard.BindUObject(this, &UMyPresentationComponent::_DisplayingCard);
}

void UMyPresentationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	FVector direction;
	float sin_Value;
	_DeltaValue += DeltaTime;

	switch (*_movementMode)
	{
	case eMyMovementMode::eNone:
		break;
	case eMyMovementMode::eWalk:
		_DisplayingMovementEffect(sin_Value = FMath::Sin(_DeltaValue * 20) * _MovementComponent->Velocity.Length() / 700 * 3, 0,
			FVector2D(FMath::Lerp(1.0f, .95f, _MovementComponent->Velocity.Length() / 700), FMath::Lerp(1.0f, .95f, _MovementComponent->Velocity.Length() / 700)), _MovementComponent->Velocity.Length() > 0 ? Movement_Walk : Movement_Idle);
		_PPBlendables->Array[1].Weight = _MovementComponent->Velocity.Length() > 0 ? 1 : 0;
		break;
	case eMyMovementMode::eFalling:
		_DisplayingMovementEffect(_MovementComponent->Velocity.Z / 700 * -10, 0,
			FVector2D(FMath::Lerp(1.0f, .95f, _MovementComponent->Velocity.Length() / 700), FMath::Lerp(1.0f, .95f, _MovementComponent->Velocity.Length() / 700)), _MovementComponent->Velocity.Z > 0 ? Movement_Jump : Movement_Falling);
		break;
	/*case eMyMovementMode::eWallRun:
		_DisplayingMovementEffect(sin_Value = FMath::Sin(_DeltaValue * 10) * _MovementComponent->Velocity.Length() / fSpeedWallRun * 3, fDirectionWallRunCamera * -3.75f,
			FVector2D(FMath::Lerp(1.0f, .91f, _MovementComponent->Velocity.Length() / fSpeedWallRun), FMath::Lerp(1.0f, .91f, _MovementComponent->Velocity.Length() / fSpeedWallRun)), Movement_WallRun);
		break;
	case eMyMovementMode::eSlide:
		_DisplayingMovementEffect(sin_Value = FMath::Sin(_DeltaValue * 2.5f) * _MovementComponent->Velocity.Length() / 700 * 3, 0,
			FVector2D(FMath::Lerp(1.0f, .925f, _MovementComponent->Velocity.Length() / fSpeedSlide), FMath::Lerp(1.0f, .925f, _MovementComponent->Velocity.Length() / fSpeedSlide)), Movement_Slide);
		break;
	case eMyMovementMode::eZipline:
		_DisplayingMovementEffect(sin_Value = FMath::Sin(_DeltaValue * 2.5f) * _MovementComponent->Velocity.Length() / fSpeedZipline * 3, 0,
			FVector2D(FMath::Lerp(1.0f, .85f, 1.0f), FMath::Lerp(1.0f, .85f, 1.0f)), Movement_Zipline);
		break;*/
	case eMyMovementMode::eDash:
		_DisplayingMovementEffect(sin_Value = FMath::Sin(_DeltaValue * 5) * _MovementComponent->Velocity.Length() / *_speedDash * 3, 0,
			FVector2D(FMath::Lerp(1.0f, .94f, _MovementComponent->Velocity.Length() / *_speedDash), FMath::Lerp(1.0f, .94f, _MovementComponent->Velocity.Length() / *_speedDash)), Movement_Dash);
		break;
	case eMyMovementMode::eHook:
		_DisplayingMovementEffect(_MovementComponent->Velocity.Length() / 1200 * 3, 0,
			FVector2D(FMath::Lerp(1.0f, .86f, 1.0f), FMath::Lerp(1.0f, .86f, 1.0f)), Movement_Hook);
		break;
	case eMyMovementMode::eVaulting:
		_DisplayingMovementEffect(_MovementComponent->Velocity.Z / 700 * -10, 0, FVector2D(FMath::Lerp(1.0f, .95f,
			_MovementComponent->Velocity.Length() / 700), FMath::Lerp(1.0f, .95f, _MovementComponent->Velocity.Length() / 700)), Movement_Vaulting);
		break;
	default:
		break;
	}
}

void UMyPresentationComponent::_ActionLineChanged(float value)
{
	_PPBlendables->Array[0].Weight = value;
}

void UMyPresentationComponent::_DisplayingCard(TArray<FCardComponents> cards, int condition)
{
	_InterfaceHUD->IDisplayingCardHUD(cards, condition);
}

void UMyPresentationComponent::_DisplayingMovementEffect(float y_pos, float angle, FVector2D scale, int movement_type)
{
	_InterfaceHUD->IFloatingPanelHUD(y_pos, angle, scale);
	_InterfaceHUD->IChangeMovementDisplayHUD(movement_type);
}

void UMyPresentationComponent::_DisplayingHealth(int health, int type)
{
	_InterfaceHUD->IDisplayingHealthHUD(health, type);
}

void UMyPresentationComponent::_DisplayingStamina(float value)
{
	_InterfaceHUD->IDisplayingStaminaHUD(value);
}
