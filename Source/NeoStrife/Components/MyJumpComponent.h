// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MyJumpComponent.generated.h"

class ACharacter;
struct FInputActionValue;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class NEOSTRIFE_API UMyJumpComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UMyJumpComponent();

private:
	ACharacter* _character;

public:	
	void Init(ACharacter* comp);
	void Jump(const FInputActionValue& value);
};
