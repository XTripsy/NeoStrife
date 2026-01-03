// Fill out your copyright notice in the Description page of Project Settings.


#include "../Refactor/MyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

AMyPlayerController::AMyPlayerController()
{
	static ConstructorHelpers::FObjectFinder<UInputMappingContext>mapping_context(TEXT("/Game/Input/IMC_Controller"));
	static ConstructorHelpers::FObjectFinder<UInputAction> jump_action(TEXT("/Game/Input/Actions/IA_Jump"));
	static ConstructorHelpers::FObjectFinder<UInputAction> move_action(TEXT("/Game/Input/Actions/IA_Move"));
	static ConstructorHelpers::FObjectFinder<UInputAction> look_action(TEXT("/Game/Input/Actions/IA_Look"));
	static ConstructorHelpers::FObjectFinder<UInputAction> attack_action(TEXT("/Game/Input/Actions/IA_Attack"));
	static ConstructorHelpers::FObjectFinder<UInputAction> switch_action(TEXT("/Game/Input/Actions/IA_Switch"));
	static ConstructorHelpers::FObjectFinder<UInputAction> gacha_action(TEXT("/Game/Input/Actions/IA_CardGacha"));
	static ConstructorHelpers::FObjectFinder<UInputAction> slide_action(TEXT("/Game/Input/Actions/IA_Slide"));
	static ConstructorHelpers::FObjectFinder<UInputAction> dash_action(TEXT("/Game/Input/Actions/IA_Dash"));
	static ConstructorHelpers::FObjectFinder<UInputAction> kick_action(TEXT("/Game/Input/Actions/IA_Kick"));
	static ConstructorHelpers::FObjectFinder<UInputAction> throw_action(TEXT("/Game/Input/Actions/IA_Throw"));
	static ConstructorHelpers::FObjectFinder<UInputAction> hook_action(TEXT("/Game/Input/Actions/IA_Hook"));

	inputMappingContext = mapping_context.Object;
	jumpAction = jump_action.Object;
	moveAction = move_action.Object;
	lookAction = look_action.Object;
	attackAction = attack_action.Object;
	switchAction = switch_action.Object;
	gachaAction = gacha_action.Object;
	slideAction = slide_action.Object;
	dashAction = dash_action.Object;
	kickAction = kick_action.Object;
	throwAction = throw_action.Object;
	hookAction = hook_action.Object;
}

void AMyPlayerController::_MoveInput(const FInputActionValue& value)
{						 
	_interfacePawn->InputValue(value, EPlayerTypeAction::eMovement);
}						  
						  
void AMyPlayerController::_JumpInput(const FInputActionValue& value)
{	
	_interfacePawn->InputValue(value, EPlayerTypeAction::eJump);
}						  
						  
void AMyPlayerController::_LookInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eLook);
}						  
						  
void AMyPlayerController::_AttackInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eAttack);
}						  
						  
void AMyPlayerController::_SwitchInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eSwitch);
}						  
						  
void AMyPlayerController::_GachaInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eGacha);
}						  
						  
void AMyPlayerController::_SlideInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eSlide);
}						  
						  
void AMyPlayerController::_DashInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eDash);
}						  
						  
void AMyPlayerController::_KickInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eKick);
}						  
						  
void AMyPlayerController::_ThrowInput(const FInputActionValue& value)
{						  
	_interfacePawn->InputValue(value, EPlayerTypeAction::eThrow);
}						  
						  
void AMyPlayerController::_HookInput(const FInputActionValue& value)
{
	_interfacePawn->InputValue(value, EPlayerTypeAction::eHook);
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(moveAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_MoveInput);
		EnhancedInputComponent->BindAction(lookAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_LookInput);
		EnhancedInputComponent->BindAction(jumpAction, ETriggerEvent::Started, this, &AMyPlayerController::_JumpInput);

		EnhancedInputComponent->BindAction(attackAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_AttackInput);
		EnhancedInputComponent->BindAction(attackAction, ETriggerEvent::Completed, this, &AMyPlayerController::_AttackInput);

		EnhancedInputComponent->BindAction(switchAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_SwitchInput);

		EnhancedInputComponent->BindAction(gachaAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_GachaInput);
		EnhancedInputComponent->BindAction(gachaAction, ETriggerEvent::Completed, this, &AMyPlayerController::_GachaInput);
		EnhancedInputComponent->BindAction(gachaAction, ETriggerEvent::Started, this, &AMyPlayerController::_GachaInput);

		EnhancedInputComponent->BindAction(slideAction, ETriggerEvent::Started, this, &AMyPlayerController::_SlideInput);
		EnhancedInputComponent->BindAction(dashAction, ETriggerEvent::Started, this, &AMyPlayerController::_DashInput);
		EnhancedInputComponent->BindAction(kickAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_KickInput);
		EnhancedInputComponent->BindAction(throwAction, ETriggerEvent::Started, this, &AMyPlayerController::_ThrowInput);

		EnhancedInputComponent->BindAction(hookAction, ETriggerEvent::Triggered, this, &AMyPlayerController::_HookInput);
		EnhancedInputComponent->BindAction(hookAction, ETriggerEvent::Completed, this, &AMyPlayerController::_HookInput);
	}
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	ACharacter* player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	_interfacePawn = Cast<IMyPawnInterface>(player);

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		Subsystem->AddMappingContext(inputMappingContext, 0);
}
