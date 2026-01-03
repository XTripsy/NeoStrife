// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/MyLookComponent.h"
#include "InputActionValue.h"

// Sets default values for this component's properties
UMyLookComponent::UMyLookComponent()
{

}


// Called when the game starts
void UMyLookComponent::Init(APawn* comp)
{
	_character = comp;
}


// Called every frame
void UMyLookComponent::Look(const FInputActionValue& value)
{
	FVector2D lookValue = value.Get<FVector2D>();

	_character->AddControllerYawInput(lookValue.X);
	_character->AddControllerPitchInput(lookValue.Y);
}

