// Fill out your copyright notice in the Description page of Project Settings.


#include "../Components/CharacterComponent.h"
#include "../Components/MyDashComponent.h"

// Sets default values for this component's properties
UMyDashComponent::UMyDashComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UMyDashComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UMyDashComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UMyDashComponent::BindDash(float value)
{

}

void UMyDashComponent::BindEndDash(float value)
{

}

void UMyDashComponent::Dash(UCharacterComponent* character, FTimerHandle timer)
{
	TweenDashVelocity = UDBTweenFloat::DOFloat("BindDashVelocity", .2f, 0, 1, EaseType::OutCubic, false);
	TweenDashVelocity->OnUpdate.AddUniqueDynamic(this, &UMyDashComponent::BindDash);
	TweenDashVelocity->OnComplete.AddUniqueDynamic(this, &UMyDashComponent::BindEndDash);

	if (GetWorld()->GetTimerManager().IsTimerActive(timer))
		GetWorld()->GetTimerManager().ClearTimer(timer);

	GetWorld()->GetTimerManager().SetTimer(timer, [&]()
		{
			if (character->GetComponentCategory(eComponentStamina) >= 3)
			{
				GetWorld()->GetTimerManager().ClearTimer(timer);
				character->SetComponentDecrease(eComponentStamina, character->GetComponentCategory(eComponentStamina), eNoneCC, 0);
				character->SetComponentIncrease(eComponentStamina, 3);
				return;
			}

			character->SetComponentIncrease(eComponentStamina, .2f);
			//InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
		}, 1.5f, true, 2
	);
}

