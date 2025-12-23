// Copyright Epic Games, Inc. All Rights Reserved.


#include "NeoStrifePlayerController.h"
#include "Blueprint/UserWidget.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

ANeoStrifePlayerController::ANeoStrifePlayerController()
{
	/* Find Object */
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

	InputMappingContext = mapping_context.Object;
	JumpAction = jump_action.Object;
	MoveAction = move_action.Object;
	LookAction = look_action.Object;
	AttackAction = attack_action.Object;
	SwitchAction = switch_action.Object;
	GachaAction = gacha_action.Object;
	SlideAction = slide_action.Object;
	DashAction = dash_action.Object;
	KickAction = kick_action.Object;
	ThrowAction = throw_action.Object;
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
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Completed, this, &ANeoStrifePlayerController::UnAttack);
		EnhancedInputComponent->BindAction(SwitchAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Switch);
		EnhancedInputComponent->BindAction(GachaAction, ETriggerEvent::Triggered, this, &ANeoStrifePlayerController::Deflect);
		EnhancedInputComponent->BindAction(GachaAction, ETriggerEvent::Completed, this, &ANeoStrifePlayerController::UnDeflect);
		EnhancedInputComponent->BindAction(GachaAction, ETriggerEvent::Started, this, &ANeoStrifePlayerController::Gacha);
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

void ANeoStrifePlayerController::UnAttack()
{
	InterfaceContorlled->IUnAttack();
}

void ANeoStrifePlayerController::Switch(const FInputActionValue& Value)
{
	float fSwitch = Value.Get<float>();

	InterfaceContorlled->ISwitch(fSwitch);
}

void ANeoStrifePlayerController::Gacha()
{
	InterfaceContorlled->ICardGacha();
}

void ANeoStrifePlayerController::Deflect()
{
	InterfaceContorlled->IDeflect();
}

void ANeoStrifePlayerController::UnDeflect()
{
	InterfaceContorlled->IUnDeflect();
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
