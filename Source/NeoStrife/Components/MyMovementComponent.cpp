// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/MyMovementComponent.h"
#include <InputActionValue.h>

// Sets default values for this component's properties
UMyMovementComponent::UMyMovementComponent()
{

}

void UMyMovementComponent::Init(APawn* comp)
{
	_character = comp;
}

void UMyMovementComponent::Move(const FInputActionValue& value)
{
	FVector2D movement = value.Get<FVector2D>();

	_character->AddMovementInput(_character->GetActorRightVector(), movement.X);
	_character->AddMovementInput(_character->GetActorForwardVector(), movement.Y);
}