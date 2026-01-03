// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/MyDashComponent.h"
#include "../Refactor/MyCharacter.h"
#include <GameFramework/CharacterMovementComponent.h>
#include <InputActionValue.h>

UMyDashComponent::UMyDashComponent()
{
	SpeedDash = 5500.f;
}

void UMyDashComponent::Init(UCharacterMovementComponent* moveComp, eMyMovementMode* movementMode)
{
	_characterMovementComponent = moveComp;
	_movementMode = movementMode;
}

void UMyDashComponent::StartDash(float value)
{
	_characterMovementComponent->Velocity = _characterMovementComponent->Velocity.GetSafeNormal() * SpeedDash * value + GetOwner()->GetActorUpVector() * -480.0f;
}

void UMyDashComponent::EndDash(float value)
{
	OnActionLineChanged.Execute(0);

	UpdateStamina();

	if (_characterMovementComponent->MovementMode == EMovementMode::MOVE_Falling)
	{
		*_movementMode = eMyMovementMode::eDash;
		return;
	}

	*_movementMode = eMyMovementMode::eWalk;
}

void UMyDashComponent::UpdateStamina()
{
	GetWorld()->GetTimerManager().SetTimer(_timerIncreaseStamina, [this]()
		{
			if (OnGetStamina.Execute() >= 3)
			{
				GetWorld()->GetTimerManager().ClearTimer(_timerIncreaseStamina);
				return;
			}

			OnUpdateStamina.Execute(.2f);
		},
		1.5f, true, 2
	);
}

void UMyDashComponent::Dash(const FInputActionValue& value)
{
	bool dash = value.Get<bool>();

	if (!dash) return;

	if (_characterMovementComponent->Velocity.Length() < 500 || *_movementMode != eMyMovementMode::eWalk ||
		_characterMovementComponent->Velocity.Length() > 800 || OnGetStamina.Execute() < 1)
		return;

	OnUpdateStamina.Execute(-1);
	OnActionLineChanged.Execute(1);

	*_movementMode = eMyMovementMode::eDash;

	_tweenDashVelocity = UDBTweenFloat::DOFloat("BindDashVelocity", .2f, 0, 1, EaseType::OutCubic, false);
	_tweenDashVelocity->OnUpdate.AddUniqueDynamic(this, &UMyDashComponent::StartDash);
	_tweenDashVelocity->OnComplete.AddUniqueDynamic(this, &UMyDashComponent::EndDash);

	if (GetWorld()->GetTimerManager().IsTimerActive(_timerIncreaseStamina))
		GetWorld()->GetTimerManager().ClearTimer(_timerIncreaseStamina);
}
