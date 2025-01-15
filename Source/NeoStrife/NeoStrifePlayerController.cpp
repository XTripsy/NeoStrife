// Copyright Epic Games, Inc. All Rights Reserved.


#include "NeoStrifePlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Blueprint/UserWidget.h"
#include "InputMappingContext.h"

ANeoStrifePlayerController::ANeoStrifePlayerController()
{
	/* Find Object */
	static ConstructorHelpers::FObjectFinder<UInputMappingContext>mapping_context(TEXT("/Game/Input/IMC_Controller"));
	InputMappingContext = mapping_context.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> jump_action(TEXT("/Game/Input/Actions/IA_Jump"));
	JumpAction = jump_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> move_action(TEXT("/Game/Input/Actions/IA_Move"));
	MoveAction = move_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> look_action(TEXT("/Game/Input/Actions/IA_Look"));
	LookAction = look_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> attack_action(TEXT("/Game/Input/Actions/IA_Attack"));
	AttackAction = attack_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> switch_action(TEXT("/Game/Input/Actions/IA_Switch"));
	SwitchAction = switch_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> slide_action(TEXT("/Game/Input/Actions/IA_Slide"));
	SlideAction = slide_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> dash_action(TEXT("/Game/Input/Actions/IA_Dash"));
	DashAction = dash_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> kick_action(TEXT("/Game/Input/Actions/IA_Kick"));
	KickAction = kick_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> throw_action(TEXT("/Game/Input/Actions/IA_Throw"));
	ThrowAction = throw_action.Object;

	static ConstructorHelpers::FObjectFinder<UInputAction> hook_action(TEXT("/Game/Input/Actions/IA_Hook"));
	HookAction = hook_action.Object;

	/* End Find Object */
}

void ANeoStrifePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Look);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ANeoStrifePlayerController::Jump);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Attack);
		EnhancedInputComponent->BindAction(SwitchAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Switch);
		EnhancedInputComponent->BindAction(SlideAction, ETriggerEvent::Started, this, &ANeoStrifePlayerController::Slide);
		EnhancedInputComponent->BindAction(DashAction, ETriggerEvent::Started, this, &ANeoStrifePlayerController::Dash);
		EnhancedInputComponent->BindAction(KickAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Kick);
		EnhancedInputComponent->BindAction(ThrowAction, ETriggerEvent::Started, this, &ANeoStrifePlayerController::Throw);
		EnhancedInputComponent->BindAction(HookAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Hook);
		EnhancedInputComponent->BindAction(HookAction, ETriggerEvent::Completed, this, &ANeoStrifePlayerController::UnHook);
	}
}

void ANeoStrifePlayerController::BeginPlay()
{
	Super::BeginPlay();

	ACharacter* player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	ObjectControlled = Cast<UObject>(player);

	InterfaceContorlled = Cast<IInterfaceControlled>(ObjectControlled);

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		Subsystem->AddMappingContext(InputMappingContext, 0);
}

void ANeoStrifePlayerController::Move(const FInputActionValue& Value)
{
	FVector2D movement_vector = Value.Get<FVector2D>();

	InterfaceContorlled->IMove(movement_vector);
}

void ANeoStrifePlayerController::Look(const FInputActionValue& Value)
{
	FVector2D look_axis_vector = Value.Get<FVector2D>();

	InterfaceContorlled->ILook(look_axis_vector);
}

void ANeoStrifePlayerController::Jump()
{
	InterfaceContorlled->IJump();
}

void ANeoStrifePlayerController::Attack()
{
	InterfaceContorlled->IAttack();
}

void ANeoStrifePlayerController::Switch(const FInputActionValue& Value)
{
	float fSwitch = Value.Get<float>();

	InterfaceContorlled->ISwitch(fSwitch);
}

void ANeoStrifePlayerController::Slide()
{
	InterfaceContorlled->ISlide();
}

void ANeoStrifePlayerController::Dash()
{
	InterfaceContorlled->IDash();
}

void ANeoStrifePlayerController::Kick()
{
	InterfaceContorlled->IKick();
}

void ANeoStrifePlayerController::Throw()
{
	InterfaceContorlled->IThrow();
}

void ANeoStrifePlayerController::Hook()
{
	InterfaceContorlled->IHook();
}

void ANeoStrifePlayerController::UnHook()
{
	InterfaceContorlled->IUnHook();
}
