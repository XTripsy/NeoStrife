// Fill out your copyright notice in the Description page of Project Settings.


#include "../Refactor/MyCharacter.h"
#include <Engine/DamageEvents.h>
#include <Camera/CameraComponent.h>
#include <Components/CapsuleComponent.h>
#include <Components/SkeletalMeshComponent.h>
#include <GameFramework/DamageType.h>
#include <Kismet/GameplayStatics.h>
#include "../Refactor/MyPlayerStateComponent.h"
#include "../Refactor/MyPresentationComponent.h"
#include "../Refactor/MyCardComponent.h"
#include "../Components/CharacterComponent.h"
#include "../Components/MyMovementComponent.h"
#include "../Components/MyLookComponent.h"
#include "../Components/MyJumpComponent.h"
#include "../Components/MyDashComponent.h"
#include "../Library/LibraryFunction.h"
#include "../Damage/BaseDamageType.h"
#include "../Interface/InterfaceDamage.h"

AMyCharacter::AMyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	Tags.Add(FName("Character"));

	ECurrentMovementMode = eMyMovementMode::eWalk;

	// capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	GetCapsuleComponent()->SetUseCCD(true);

	// character movement
	GetCharacterMovement()->AirControl = 15.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 10;
	GetCharacterMovement()->MaxWalkSpeed = 700.0f;
	GetCharacterMovement()->JumpZVelocity = 420 * 1.1f;

	// camera
	firstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	firstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	firstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f));
	firstPersonCameraComponent->bUsePawnControlRotation = true;

	// components
	playerStateComponent = CreateDefaultSubobject<UMyPlayerStateComponent>(TEXT("PlayerState"));

	movementComponent = CreateDefaultSubobject<UMyMovementComponent>(TEXT("MovementComponent"));
	movementComponent->Init(this);

	lookComponent = CreateDefaultSubobject<UMyLookComponent>(TEXT("LookComponent"));
	lookComponent->Init(this);

	jumpComponent = CreateDefaultSubobject<UMyJumpComponent>(TEXT("JumpComponent"));
	jumpComponent->Init(this);

	dashComponent = CreateDefaultSubobject<UMyDashComponent>(TEXT("DashComponent"));
	dashComponent->Init(GetCharacterMovement(), &ECurrentMovementMode);

	cardComponent = CreateDefaultSubobject<UMyCardComponent>(TEXT("CardComponent"));

	presentationComponent = CreateDefaultSubobject<UMyPresentationComponent>(TEXT("Presentation"));
	presentationComponent->Init(firstPersonCameraComponent, GetCharacterMovement(), &ECurrentMovementMode);
	// end components

	// character comp
	characterComponent = CreateDefaultSubobject<UCharacterComponent>(TEXT("CharacterComponent"));
	characterComponent->RegisterComponent();
	characterComponent->fMaxHealth = 3;
	characterComponent->fMaxStamina = 3;
	characterComponent->SetComponentIncrease(eComponentHealth, 3);
	characterComponent->SetComponentIncrease(eComponentStamina, 3);
}

// Called when the game starts or when spawned
void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AMyCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	GetCharacterMovement()->MaxWalkSpeed = 700.0f;
	GetCharacterMovement()->AirControl = 15.0f;
	GetCharacterMovement()->GravityScale = 1;
	GetCharacterMovement()->SetWalkableFloorAngle(44);
	presentationComponent->ChangeCrosshair(DefaultCrosshair);

	if (ECurrentMovementMode == eMyMovementMode::eDash)
		ECurrentMovementMode = eMyMovementMode::eWalk;
}

void AMyCharacter::OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PreviousMovementMode, PreviousCustomMode);

	switch (GetCharacterMovement()->MovementMode)
	{
	case MOVE_None:
		break;
	case MOVE_Walking:

		if (ECurrentMovementMode == eMyMovementMode::eFalling || ECurrentMovementMode == eMyMovementMode::eVaulting)
			ECurrentMovementMode = eMyMovementMode::eWalk;

		if (ECurrentMovementMode == eMyMovementMode::eWallRun)
		{
			//UnWallRunProcess();
			ECurrentMovementMode = eMyMovementMode::eWalk;
		}

		break;
	case MOVE_Falling:

		if (ECurrentMovementMode == eMyMovementMode::eWallRun || ECurrentMovementMode == eMyMovementMode::eZipline ||
			ECurrentMovementMode == eMyMovementMode::eSlide || ECurrentMovementMode == eMyMovementMode::eHook || ECurrentMovementMode == eMyMovementMode::eVaulting)
			return;

		ECurrentMovementMode = eMyMovementMode::eFalling;

		break;
	default:
		break;
	}
}

float AMyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (DamageEvent.DamageTypeClass->GetDefaultObject<UDamageType>() == nullptr) return DamageAmount;
	const UDamageType* damage_type = DamageEvent.DamageTypeClass->GetDefaultObject<UDamageType>();
	const IInterfaceDamage* IDamage = Cast<IInterfaceDamage>(damage_type);
	float damage = IDamage->IDamageComponents().fDamage;
	eDamageCrowdControl eDamageCC = IDamage->IDamageComponents().eDamageType;
	float abilityTime = IDamage->IDamageComponents().fAbilityTime;
	characterComponent->UpdateHealth(damage, eDamageCC, abilityTime);
	LibraryFunction::LibraryCameraShake(UGameplayStatics::GetPlayerController(GetWorld(), 0)->PlayerCameraManager, CameraShakeDamaged);
	return DamageAmount;
}

// Called every frame
void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyCharacter::InputValue(const FInputActionValue& value, EPlayerTypeAction typeAction)
{
	switch (typeAction)
	{
	case EPlayerTypeAction::eMovement:
		movementComponent->Move(value);
		break;
	case EPlayerTypeAction::eJump:
		jumpComponent->Jump(value);
		break;
	case EPlayerTypeAction::eLook:
		lookComponent->Look(value);
		break;
	case EPlayerTypeAction::eAttack:
		break;
	case EPlayerTypeAction::eSwitch:
		cardComponent->SwapCard(value);
		break;
	case EPlayerTypeAction::eGacha:
		break;
	case EPlayerTypeAction::eDash:
		dashComponent->Dash(value);
		break;
	case EPlayerTypeAction::eSlide:
		break;
	case EPlayerTypeAction::eKick:
		break;
	case EPlayerTypeAction::eThrow:
		break;
	case EPlayerTypeAction::eHook:
		break;
	case EPlayerTypeAction::eDeflect:
		break;
	default:
		break;
	}
}

void AMyCharacter::IAddCard(FCardComponents card)
{
	cardComponent->AddCard(card);
}

