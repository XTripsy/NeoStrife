// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/MyJumpComponent.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"

// Sets default values for this component's properties
UMyJumpComponent::UMyJumpComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UMyJumpComponent::Init(ACharacter* comp)
{
	_character = comp;
}

// Called every frame
void UMyJumpComponent::Jump(const FInputActionValue& value)
{
	bool jump = value.Get<bool>();

	if (!jump) return;

	_character->Jump();
}

