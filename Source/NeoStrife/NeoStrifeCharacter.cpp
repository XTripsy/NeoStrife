// Copyright Epic Games, Inc. All Rights Reserved.

#include "NeoStrifeCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/LocalPlayer.h"
#include "Components/CharacterComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/HUD.h"
#include "GameFramework/DamageType.h"
#include "Library/LibraryFunction.h"
#include "Library/LibraryCard.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

ANeoStrifeCharacter::ANeoStrifeCharacter()
{
	Tags.Add(FName("Character"));

	eCurrentMovementMode = eeMovementMode::eWalk;

	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	GetCapsuleComponent()->SetUseCCD(true);

	GetCharacterMovement()->AirControl = 15.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 10;

	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	SceneCaptureComponent2D = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponent2D"));
	SceneCaptureComponent2D->SetupAttachment(FirstPersonCameraComponent);
	SceneCaptureComponent2D->ProjectionType = ECameraProjectionMode::Orthographic;
	SceneCaptureComponent2D->bCaptureEveryFrame = false;

	static ConstructorHelpers::FObjectFinder<UMaterialInstance> material_flipbook(TEXT("/Game/Card/Sword/MI_PaperFlipbook"));
	PaperFlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("PaperFlipbookComponent"));
	PaperFlipbookComponent->SetupAttachment(SceneCaptureComponent2D);
	PaperFlipbookComponent->SetGenerateOverlapEvents(false);
	PaperFlipbookComponent->SetCollisionProfileName(TEXT("NoCollision"));
	PaperFlipbookComponent->bOnlyOwnerSee = true;
	PaperFlipbookComponent->SetLooping(false);
	PaperFlipbookComponent->SetPlayRate(1);
	PaperFlipbookComponent->SetRelativeLocation(FVector::ForwardVector * 11);
	PaperFlipbookComponent->SetRelativeRotation(FRotator(0, 90, 0));
	PaperFlipbookComponent->SetRelativeScale3D(FVector(.075f, .075f, .075f));
	PaperFlipbookComponent->SetMaterial(0, material_flipbook.Object);

	CharacterComponent = CreateDefaultSubobject<UCharacterComponent>(TEXT("CharacterComponent"));
	CharacterComponent->RegisterComponent();
	CharacterComponent->fMaxHealth = 3;
	CharacterComponent->fMaxStamina = 3;
	CharacterComponent->SetComponentIncrease(eComponentHealth, 3);
	CharacterComponent->SetComponentIncrease(eComponentStamina, 3);

	CharacterComponent->SetSlowFunction
	(
		[this]()
		{
			FVector CurrentVelocity = GetCharacterMovement()->Velocity;
			float CurrentSpeed = CurrentVelocity.Size();
			FVector ClampedVelocity = CurrentVelocity.GetSafeNormal() * FMath::Clamp(CurrentSpeed, 0.0f, CharacterComponent->fMaxVelocity);
			GetCharacterMovement()->Velocity = ClampedVelocity;
		},
		[this]()
		{
			GetWorld()->GetTimerManager().ClearTimer(CharacterComponent->TimerLoopSlowCC);
		}
	);

	CharacterComponent->SetStuntFunction
	(
		[this]() {},
		[this]()
		{
			GetWorld()->GetTimerManager().ClearTimer(CharacterComponent->TimerLoopStuntCC);
		}
	);

	CharacterComponent->SetCardFunction
	(
		[this]()
		{
			bIsDisableCard = true;
			InterfaceHUD->IDisplayDisableCardHUD(bIsDisableCard);
		}, 
		[this]()
		{
			bIsDisableCard = false;
			InterfaceHUD->IDisplayDisableCardHUD(bIsDisableCard);
		}
	);

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> material_action_line(TEXT("/Game/PostProcess/PP_ActionLine"));
	PPMaterialActionLine = material_action_line.Object;

	fSpeedWallRun = 1000.0f;
	fSpeedSlide = 800.0f;
	fSpeedZipline = 1250.0f;//1000.0f;
	fSpeedDash = 5500.f;
	GetCharacterMovement()->MaxWalkSpeed = 700.0f;
	GetCharacterMovement()->JumpZVelocity = 420*1.1f;

	iLengthCard = 5;
}

void ANeoStrifeCharacter::BeginPlay()
{
	Super::BeginPlay();
	InterfaceHUD = Cast<IInterfaceHUD>(UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetHUD());
	InterfaceGameMode = Cast<IInterfaceGameMode>(GetWorld()->GetAuthGameMode());

	UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(PPMaterialActionLine, this);
	FirstPersonCameraComponent->PostProcessSettings.AddBlendable(DynamicMaterial, 0.0f);

	PPMaterialActionLine = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/PostProcess/PP_RunLine"));
	DynamicMaterial = UMaterialInstanceDynamic::Create(PPMaterialActionLine, this);
	FirstPersonCameraComponent->PostProcessSettings.AddBlendable(DynamicMaterial, 0.0f);

	PPBlendables = &FirstPersonCameraComponent->PostProcessSettings.WeightedBlendables;

}

void ANeoStrifeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector direction;
	float sin_Value;
	DeltaValue += DeltaTime;

	switch (eCurrentMovementMode)
	{
		case eNone:
			break;
		case eWalk:
			DisplayingMovementEffect(sin_Value = FMath::Sin(DeltaValue * 20) * GetCharacterMovement()->Velocity.Length() / 700 * 3, 0,
				FVector2D(FMath::Lerp(1.0f, .95f, GetCharacterMovement()->Velocity.Length() / 700), FMath::Lerp(1.0f, .95f, GetCharacterMovement()->Velocity.Length() / 700)), GetCharacterMovement()->Velocity.Length() > 0 ? Movement_Walk : Movement_Idle);
			PPBlendables->Array[1].Weight = GetCharacterMovement()->Velocity.Length() > 0 ? 1 : 0;
			Zipline();
			Sliding();
			Hook();
			break;
		case eFalling:
			DisplayingMovementEffect(GetCharacterMovement()->Velocity.Z / 700 * -10, 0,
				FVector2D(FMath::Lerp(1.0f, .95f, GetCharacterMovement()->Velocity.Length() / 700), FMath::Lerp(1.0f, .95f, GetCharacterMovement()->Velocity.Length() / 700)), GetCharacterMovement()->Velocity.Z > 0 ? Movement_Jump : Movement_Falling);
			WallRun();
			Hook();
			break;
		case eWallRun:
			DisplayingMovementEffect(sin_Value = FMath::Sin(DeltaValue * 10) * GetCharacterMovement()->Velocity.Length() / fSpeedWallRun * 3, fDirectionWallRunCamera * -3.75f,
				FVector2D(FMath::Lerp(1.0f, .91f, GetCharacterMovement()->Velocity.Length() / fSpeedWallRun), FMath::Lerp(1.0f, .91f, GetCharacterMovement()->Velocity.Length() / fSpeedWallRun)), Movement_WallRun);
			WallRun();
			break;
		case eSlide:
			DisplayingMovementEffect(sin_Value = FMath::Sin(DeltaValue * 2.5f) * GetCharacterMovement()->Velocity.Length() / 700 * 3, 0,
				FVector2D(FMath::Lerp(1.0f, .925f, GetCharacterMovement()->Velocity.Length() / fSpeedSlide), FMath::Lerp(1.0f, .925f, GetCharacterMovement()->Velocity.Length() / fSpeedSlide)), Movement_Slide);
			SlideCondition();
			break;
		case eZipline:
			DisplayingMovementEffect(sin_Value = FMath::Sin(DeltaValue * 2.5f) * GetCharacterMovement()->Velocity.Length() / fSpeedZipline * 3, 0,
				FVector2D(FMath::Lerp(1.0f, .85f, 1.0f), FMath::Lerp(1.0f, .85f, 1.0f)), Movement_Zipline);
			Zipline();
			break;
		case eDash:
			DisplayingMovementEffect(sin_Value = FMath::Sin(DeltaValue * 5) * GetCharacterMovement()->Velocity.Length() / fSpeedDash * 3, 0,
				FVector2D(FMath::Lerp(1.0f, .94f, GetCharacterMovement()->Velocity.Length() / fSpeedDash), FMath::Lerp(1.0f, .94f, GetCharacterMovement()->Velocity.Length() / fSpeedDash)), Movement_Dash);
			GetCharacterMovement()->Velocity = GetCharacterMovement()->Velocity / 1.25f + GetActorUpVector() * -980;
			break;
		case eHook:
			DisplayingMovementEffect(GetCharacterMovement()->Velocity.Length() / 1200 * 3, 0,
				FVector2D(FMath::Lerp(1.0f, .86f, 1.0f), FMath::Lerp(1.0f, .86f, 1.0f)), Movement_Hook);
			break;
		case eVaulting:
			DisplayingMovementEffect(GetCharacterMovement()->Velocity.Z / 700 * -10, 0, FVector2D(FMath::Lerp(1.0f, .95f, 
				GetCharacterMovement()->Velocity.Length() / 700), FMath::Lerp(1.0f, .95f, GetCharacterMovement()->Velocity.Length() / 700)), Movement_Vaulting);
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	GetCharacterMovement()->MaxWalkSpeed = 700.0f;
	GetCharacterMovement()->AirControl = 15.0f;
	GetCharacterMovement()->GravityScale = 1;
	GetCharacterMovement()->SetWalkableFloorAngle(44);
	InterfaceHUD->IChangeCrosshairHUD(DefaultCrosshair);

	if (eCurrentMovementMode == eeMovementMode::eDash)
		eCurrentMovementMode = eeMovementMode::eWalk;
}

void ANeoStrifeCharacter::OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PreviousMovementMode, PreviousCustomMode);

	switch (GetCharacterMovement()->MovementMode)
	{
		case MOVE_None:
			break;
		case MOVE_Walking:

			if (eCurrentMovementMode == eeMovementMode::eFalling || eCurrentMovementMode == eeMovementMode::eVaulting)
				eCurrentMovementMode = eeMovementMode::eWalk;

			if (eCurrentMovementMode == eeMovementMode::eWallRun)
			{
				UnWallRunProcess();
				eCurrentMovementMode = eeMovementMode::eWalk;
			}

			break;
		case MOVE_Falling:

			if (eCurrentMovementMode == eeMovementMode::eWallRun || eCurrentMovementMode == eeMovementMode::eZipline || 
				eCurrentMovementMode == eeMovementMode::eSlide || eCurrentMovementMode == eeMovementMode::eHook || eCurrentMovementMode == eeMovementMode::eVaulting)
				return;

			eCurrentMovementMode = eeMovementMode::eFalling;

			break;
		default:
			break;
	}
}

float ANeoStrifeCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (DamageEvent.DamageTypeClass->GetDefaultObject<UDamageType>() == nullptr) return DamageAmount;
	const UDamageType* damage_type = DamageEvent.DamageTypeClass->GetDefaultObject<UDamageType>();
	const IInterfaceDamage* IDamage = Cast<IInterfaceDamage>(damage_type);
	float damage = IDamage->IDamageComponents().fDamage;
	float abilityTime = IDamage->IDamageComponents().fAbilityTime;
	eDamageCrowdControl eDamageCC = IDamage->IDamageComponents().eDamageType;
	CharacterComponent->SetComponentDecrease(eComponentHealth, damage, eDamageCC, abilityTime);
	LibraryFunction::LibraryCameraShake(UGameplayStatics::GetPlayerController(GetWorld(), 0)->PlayerCameraManager, CameraShakeDamaged);
	InterfaceHUD->IDisplayingHealthHUD(CharacterComponent->GetComponentCategory(eComponentHealth), DecreaseHealth);
	return DamageAmount;
}

void ANeoStrifeCharacter::BindBloodSplatterEndCamera(float value)
{
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .25f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
}

void ANeoStrifeCharacter::DisplayingMovementEffect(float y_pos, float angle, FVector2D scale, int movement_type)
{
	InterfaceHUD->IFloatingPanelHUD(y_pos, angle, scale);
	InterfaceHUD->IChangeMovementDisplayHUD(movement_type);
}


#pragma region Wall Run

void ANeoStrifeCharacter::WallRun()
{
	FVector start = GetActorLocation();
	float radius = 60.0f;
	float half_height = 80.0f;

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, start, radius, half_height, ECC_WallRun, this, false,
		[this](FHitResult hit)
		{
			if (GetCharacterMovement()->Velocity.Z > 0)
				return;

			fDirectionWallRunCamera = FVector::DotProduct(hit.Normal.GetSafeNormal(), GetActorRightVector());
			fDirectionWallRunCamera = FMathf::Clamp(fDirectionWallRunCamera, -1, 1);


			float direction_check = FVector::DotProduct(hit.GetActor()->GetActorForwardVector(), FirstPersonCameraComponent->GetForwardVector());

			if ((direction_check > -.9f && direction_check < .9f) && eCurrentMovementMode != eeMovementMode::eWallRun)
				return;

			if (GetCharacterMovement()->Velocity.Length() < 200)
			{
				UnWallRunProcess();
				eCurrentMovementMode = eeMovementMode::eWalk;
				return;
			}

			OnWallRunProcess(hit);

		},
		[this]()
		{
			UnWallRunProcess();
		}
	);
}

void ANeoStrifeCharacter::OnWallRunProcess(FHitResult hit)
{
	FRotator control_rotation = GetWorld()->GetFirstPlayerController()->GetControlRotation();

	if (!bDoOnceWallRun)
	{
		bDoOnceWallRun = true;
		eCurrentMovementMode = eeMovementMode::eWallRun;
		fDirectionWallRun = FVector::DotProduct(hit.GetActor()->GetActorForwardVector(), FirstPersonCameraComponent->GetForwardVector()) > 0 ? 1 : -1;
		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 110, EaseType::Linear, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		GetCharacterMovement()->SetPlaneConstraintEnabled(true);
		GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0, 0, 1));
		GetCharacterMovement()->AirControl = 0.0f;
		GetCharacterMovement()->GravityScale = 0.0f;
		TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 0, 1, EaseType::Linear, false);
		TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
	}

	GetCharacterMovement()->Velocity = hit.GetActor()->GetActorForwardVector() * fSpeedWallRun * fDirectionWallRun;
	TweenWallRunCamera = UDBTweenFloat::DOFloat("BindWallRunCamera", .2f, control_rotation.Roll, fDirectionWallRunCamera * 10, EaseType::Linear, false);
	TweenWallRunCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindWallRunCamera);
}

void ANeoStrifeCharacter::UnWallRunProcess()
{
	if (eCurrentMovementMode != eeMovementMode::eWallRun) 
		return;

	TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 1, 0, EaseType::Linear, false);
	TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);

	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .7f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);

	TweenWallRunCamera = UDBTweenFloat::DOFloat("BindWallRunCamera", .7f, fDirectionWallRunCamera * 10, 0, EaseType::Linear, false);
	TweenWallRunCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindWallRunCamera);

	GetCharacterMovement()->SetPlaneConstraintEnabled(false);
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0, 0, 0));
	GetCharacterMovement()->GravityScale = 1.0f;
	GetCharacterMovement()->AirControl = 2.5f;

	bDoOnceWallRun = false;
	eCurrentMovementMode = eeMovementMode::eFalling;
}

void ANeoStrifeCharacter::WallRunJump()
{
	FVector start = GetActorLocation();
	float radius = 60.0f;
	float half_height = 80.0f;

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, start, radius, half_height, ECC_Visibility, this, false,
		[this](FHitResult hit)
		{
			LaunchCharacter(hit.Normal.GetSafeNormal() * 400 + hit.GetActor()->GetActorForwardVector() * 
				fDirectionWallRun * 400 + GetActorUpVector() * 400, true, true);
		},
		[this]() { }
	);
}

void ANeoStrifeCharacter::BindWallRunCamera(float value)
{
	FRotator control_rotation = GetWorld()->GetFirstPlayerController()->GetControlRotation();
	control_rotation.Roll =  value;
	GetWorld()->GetFirstPlayerController()->SetControlRotation(control_rotation);
}

void ANeoStrifeCharacter::BindCameraPOV(float value)
{
	FirstPersonCameraComponent->FieldOfView = value;
}

#pragma endregion

#pragma region Slide

void ANeoStrifeCharacter::SlideCondition()
{
	float length = bIsCanStandSlide ? 100 : 150;
	FVector start = GetActorLocation();
	FVector end = vDirectionForwardSlide * length + start;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[this](FHitResult hit)
		{
			bIsCanForwardSlide = false;

			if (!bIsCanStandSlide && !bIsReverseSlide && !bIsSliding)
			{
				SlideReverse();
				return;
			}

			if (bIsCanStandSlide && !bIsReverseSlide)
			{
				TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .2f, 1, 0, EaseType::Linear, false);
				TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
				bIsReverseSlide = true;
				TweenSlideVelocity->DBTweenStop("BindSlideVelocity");
				TweenSlideEnd->DBTweenStop("BindSlideEnd");
				TweenSlideCamera->DBTweenStop("BindSlideCamera");
				TweenCameraPOV->DBTweenStop("BindCameraPOV");
				TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .3f, 48.0f, 96.0f, EaseType::OutCubic, false);
				TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
				TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
				TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
				eCurrentMovementMode = eeMovementMode::eWalk;
				bIsCanStandSlide = true;
				bIsCanForwardSlide = true;
				bIsReverseSlide = false;
			}
		},
		[this]() { }
	);

	start = GetActorLocation() + GetActorForwardVector() * 250;
	end = GetActorUpVector() * -1000 + start;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[this](FHitResult hit)
		{
			bIsCanJumpSliding = false;
		},
		[this]()
		{
			bIsCanJumpSliding = true;
		}
	);
}

void ANeoStrifeCharacter::Slide()
{
	if (GetCharacterMovement()->Velocity.Length() < 250 || eCurrentMovementMode != eeMovementMode::eWalk)
		return;

	CharacterComponent->SetComponentDecrease(eComponentStamina, 1, eNoneCC, 0);
	InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);

	GetWorld()->GetTimerManager().PauseTimer(TimerIncreaseStamina);

	if (GetWorld()->GetTimerManager().IsTimerActive(TimerIncreaseStamina))
		GetWorld()->GetTimerManager().ClearTimer(TimerIncreaseStamina);

	GetWorld()->GetTimerManager().SetTimer(TimerIncreaseStamina, [this]()
		{
			if (CharacterComponent->GetComponentCategory(eComponentStamina) >= 3)
			{
				GetWorld()->GetTimerManager().ClearTimer(TimerIncreaseStamina);
				CharacterComponent->SetComponentDecrease(eComponentStamina, CharacterComponent->GetComponentCategory(eComponentStamina), eNoneCC, 0);
				CharacterComponent->SetComponentIncrease(eComponentStamina, 3);
				return;
			}

			CharacterComponent->SetComponentIncrease(eComponentStamina, .2f);
			InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
		}, 1.0f, true, 2);

	vDirectionSlide = GetActorForwardVector();
	vDirectionForwardSlide = vDirectionSlide;
	TweenSlideVelocity = UDBTweenFloat::DOFloat("BindSlideVelocity", 1.0f, 1, 2, EaseType::OutCubic, false);
	TweenSlideVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideVelocityUpdate);
	TweenSlideVelocity->OnFirst.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
	TweenSlideVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
	TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 0, 1, EaseType::Linear, false);
	TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
}

void ANeoStrifeCharacter::Sliding()
{
	FVector start = GetActorLocation();
	FVector end = GetActorUpVector() * -1000 + start;
	float deg;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Sliding, this, false,
		[&](FHitResult hit)
		{
			deg = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(hit.ImpactNormal, GetActorForwardVector())));

			if (deg < 90)
			{
				TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 0, 1, EaseType::Linear, false);
				TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
				bIsSliding = true;
				vDirectionSlide = FVector(hit.ImpactNormal.X, hit.ImpactNormal.Y, 0).GetSafeNormal();
				vDirectionForwardSlide = vDirectionSlide;
				TweenSlideVelocity = UDBTweenFloat::DOFloat("BindSlideVelocity", .2f, 1, 2, EaseType::OutCubic, false);
				TweenSlideVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideVelocityUpdate);
				TweenSlideVelocity->OnFirst.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
				TweenSlideVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
				return;
			}

			bIsSliding = false;
		},
		[this]() { }
	);
}

void ANeoStrifeCharacter::SlideEnd()
{
	TweenSlideEnd = UDBTweenFloat::DOFloat("BindSlideEnd", .3f, 2.0f, 1.0f, EaseType::InQuart, false);
	TweenSlideEnd->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideEndUpdate);
	TweenSlideEnd->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideEndOnce);
	TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .3f, 48.0f, 96.0f, EaseType::OutCubic, false);
	TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::OutCubic, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
	TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .2f, 1, 0, EaseType::Linear, false);
	TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
}

void ANeoStrifeCharacter::SlideCantStand()
{
	TweenSlideVelocity = UDBTweenFloat::DOFloat("BindSlideVelocity", .1f, 2, 2, EaseType::Linear, false);
	TweenSlideVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideVelocityUpdate);
	TweenSlideVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
}

void ANeoStrifeCharacter::SlideReverse()
{
	TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .2f, 1, 0, EaseType::Linear, false);
	TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
	bIsReverseSlide = true;
	TweenSlideVelocity->DBTweenStop("BindSlideVelocity");
	TweenSlideEnd->DBTweenStop("BindSlideEnd");
	TweenSlideCamera->DBTweenStop("BindSlideCamera");
	TweenCameraPOV->DBTweenStop("BindCameraPOV");

	vDirectionSlide = -vDirectionSlide;
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .1f, FirstPersonCameraComponent->FieldOfView, 110, EaseType::Linear, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
	TweenSlideVelocity = UDBTweenFloat::DOFloat("BindSlideVelocity", .15f, 1.5, 2, EaseType::OutCubic, false);
	TweenSlideVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideVelocityUpdate);
	TweenSlideVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
}

void ANeoStrifeCharacter::BindSlideOnce(float value)
{
	FVector start_true, start_false, start_line, end_line;
	float half_height, radius, deg;

	switch ((int)value)
	{
		case 1:
			TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .2f, 96.0f, 48.0f, EaseType::OutCubic, false);
			TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
			TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, 90, 110, EaseType::Linear, false);
			TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
			break;
		case 2:
			start_true = (GetActorForwardVector() * 80) + (GetActorUpVector() * 50) + GetActorLocation();
			start_false = GetActorLocation();
			start_line = GetActorLocation();
			end_line = GetActorUpVector() * -1000 + start_line;
			radius = 48.0f;
			half_height = 55.0f;

			LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_line, end_line, ECC_Visibility, this, false,
				[&](FHitResult hit)
				{
					deg = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(hit.ImpactNormal, vDirectionSlide)));

					if (deg < 90)
						SlideCantStand();
				},
				[this]() { }
			);

			if (deg < 90)
				return;

			LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start_true, start_true, radius, half_height, ECC_Visibility, this, false,
				[this](FHitResult hit)
				{
					SlideCantStand();
				},
				[&]()
				{
					LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start_false, start_false, radius, half_height, ECC_Visibility, this, false,
						[this](FHitResult hit)
						{
							SlideCantStand();
						},
						[&]()
						{
							SlideEnd();
						}
					);
				}
			);
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::BindSlideEndOnce(float value)
{
	bIsCanStandSlide = true;
	bIsCanForwardSlide = true;
	bIsReverseSlide = false;
	bIsSliding = false;
	eCurrentMovementMode = eeMovementMode::eWalk;
}

void ANeoStrifeCharacter::BindSlideVelocityUpdate(float value)
{
	FVector start = GetActorUpVector() * 40 + GetActorLocation();
	float half_height = 55.0f, radius = 48.0f;

	eCurrentMovementMode = eeMovementMode::eSlide;
	GetCharacterMovement()->Velocity = vDirectionSlide * value * fSpeedSlide + FVector(0, 0, -980.0f);

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, start, radius, half_height, ECC_Visibility, this, false,
		[&](FHitResult hit) { bIsCanStandSlide = false; }, [&]() { bIsCanStandSlide = true; } );

	start = GetActorLocation();
	FVector end = GetActorUpVector() * -1000 + start;
	float deg;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Sliding, this, false,
		[&](FHitResult hit)
		{
			deg = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(hit.ImpactNormal, vDirectionForwardSlide)));

			if (deg < 90)
			{
				bIsSliding = true;
				vDirectionSlide = FMath::Lerp(vDirectionSlide, FVector(hit.ImpactNormal.X, hit.ImpactNormal.Y, 0).GetSafeNormal(), .035f);
				vDirectionForwardSlide = vDirectionSlide;
				return;
			}

			bIsSliding = false;
		},
		[this]() 
		{
			if (!bIsSliding) return;
			SlideEnd();
			BindSlideEndOnce(0);
		}
	);
}

void ANeoStrifeCharacter::BindSlideCameraUpdate(float value)
{
	GetCapsuleComponent()->SetCapsuleHalfHeight(value);
}

void ANeoStrifeCharacter::BindSlideEndUpdate(float value)
{
	GetCharacterMovement()->Velocity = vDirectionSlide * value * fSpeedSlide + FVector(0, 0, -980.0f);
}

#pragma endregion

#pragma region Dash

void ANeoStrifeCharacter::BindDash(float value)
{
	GetCharacterMovement()->Velocity = GetCharacterMovement()->Velocity.GetSafeNormal() * fSpeedDash * value + GetActorUpVector() * -480.0f;
}

void ANeoStrifeCharacter::BindEndDash(float value)
{
	PPBlendables->Array[0].Weight = 0;

	if (GetCharacterMovement()->MovementMode == EMovementMode::MOVE_Falling)
	{
		eCurrentMovementMode = eeMovementMode::eDash;
		return;
	}

	eCurrentMovementMode = eeMovementMode::eWalk;
}

#pragma endregion

#pragma region Zipline

void ANeoStrifeCharacter::Zipline()
{
	FVector start = GetActorLocation() - GetActorUpVector() * 75.0f;
	FVector end = GetActorUpVector() * -85 + start;
	float radius = 25.0f;

	LibraryFunction::LibrarySphereTraceByChannel(GetWorld(), start, end, radius, ECC_Zipline, this, false,
		[this](FHitResult hit)
		{
			OnZiplineProcess(hit);
		},
		[this]() { }
	);
}

void ANeoStrifeCharacter::OnZiplineProcess(FHitResult hit)
{
	FVector world_location = GetCapsuleComponent()->GetComponentLocation();

	if (!bDoOnceZipline)
	{
		TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 0, 1, EaseType::Linear, false);
		TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
		bDoOnceZipline = true;
		uZipline = hit.GetActor()->FindComponentByClass<USplineComponent>();

		if (!uZipline)
			return;

		if (TweenCameraPOV->DBTweenPlay("BindCameraPOV"))
		{
			FirstPersonCameraComponent->FieldOfView = 90;
			TweenCameraPOV->DBTweenStop("BindCameraPOV");
		}

		if (TweenSlideCamera->DBTweenPlay("BindSlideCamera"))
		{
			GetCapsuleComponent()->SetCapsuleHalfHeight(96);
			TweenSlideCamera->DBTweenStop("BindSlideCamera");
		}

		FVector spline_point_location = uZipline->FindLocationClosestToWorldLocation(world_location, ESplineCoordinateSpace::World);

		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .4f, 90, 125, EaseType::OutCubic, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		TweenZiplinePosition = UDBTweenVector3D::DOVector3D("ZiplinePosition", .2f, world_location, spline_point_location, EaseType::OutCubic, false);
		TweenZiplinePosition->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindZiplinePositionUpdate);

		FRotator spline_point_rotation = uZipline->FindRotationClosestToWorldLocation(world_location, ESplineCoordinateSpace::World);
		FVector direction = GetActorForwardVector();
		FVector spline_direction = spline_point_rotation.Vector();
		float dot = FVector::DotProduct(direction, spline_direction);
		iDirectionZipline = FMath::Sign(dot);
		fLengthZipline = iDirectionZipline > 0 ? uZipline->GetSplineLength() : 0;
	}

	FVector spline_point_location = uZipline->FindLocationClosestToWorldLocation(world_location, ESplineCoordinateSpace::World);
	FRotator spline_point_rotation = uZipline->FindRotationClosestToWorldLocation(world_location, ESplineCoordinateSpace::World);
	FVector spline_direction = spline_point_rotation.Vector();

	float current_distance = uZipline->GetDistanceAlongSplineAtLocation(world_location, ESplineCoordinateSpace::World);
		
	if (FMath::IsNearlyEqual(current_distance, fLengthZipline, 10.0f))
	{
		GetCharacterMovement()->Velocity = FVector::Zero();
		LaunchCharacter(spline_direction.GetSafeNormal() * 400 * iDirectionZipline + GetActorUpVector() * 250, false, false);
		bDoOnceZipline = false;
		eCurrentMovementMode = eeMovementMode::eFalling;
		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .4f, 125, 90, EaseType::OutCubic, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 1, 0, EaseType::Linear, false);
		TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
	}
	else
	{
		eCurrentMovementMode = eeMovementMode::eZipline;
		GetCharacterMovement()->Velocity = FMath::VInterpTo(GetCharacterMovement()->Velocity, spline_direction * fSpeedZipline * iDirectionZipline, GetWorld()->GetDeltaSeconds(), 1000.0f);
	}
}

void ANeoStrifeCharacter::UnZiplineProcess()
{
	bDoOnceZipline = false;
	TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 1, 0, EaseType::Linear, false);
	TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
	GetCharacterMovement()->Velocity = GetCharacterMovement()->Velocity/2;
	eCurrentMovementMode = eeMovementMode::eFalling;
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .85f, 125, 90, EaseType::OutCubic, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
}

void ANeoStrifeCharacter::BindZiplinePositionUpdate(FVector value)
{
	GetCapsuleComponent()->SetWorldLocation(value);
}

#pragma endregion

#pragma region Vaulting

bool ANeoStrifeCharacter::Vaulting()
{
	if (GetCharacterMovement()->Velocity.Length() > 300)
		ThicknessVaulting();
	
	if (bIsCanVaulting)
	{
		TweenSlideCamera->DBTweenStop("BindSlideCamera");
		TweenZiplinePosition = UDBTweenVector3D::DOVector3D("ZiplinePosition", .3f, GetActorLocation(), vDirectionVaulting, EaseType::Linear, false);
		TweenZiplinePosition->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindZiplinePositionUpdate);
		TweenZiplinePosition->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindLaunchVaulting);
		GetCapsuleComponent()->SetCapsuleRadius(fHeightVaulting);
		TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .15f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight(), fHeightVaulting, EaseType::OutCubic, false);
		TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
		GetCharacterMovement()->GravityScale = 0;
		eCurrentMovementMode = eeMovementMode::eVaulting;
	}

	return bIsCanVaulting;
}

void ANeoStrifeCharacter::ThicknessVaulting()
{
	FVector start_front_thickness = GetActorLocation() + GetActorUpVector() * -80;
	FVector end_front_thickness = GetActorForwardVector() * 300 + start_front_thickness;
	FVector start_back_thickness, end_back_thickness;

	float mid_location;
	FVector start_width, end_width;
	bIsCanVaulting = false;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_front_thickness, end_front_thickness, ECC_Vaulting, this, false,
		[&](FHitResult hit_front_thickness)
		{
			start_back_thickness = hit_front_thickness.Location + (GetActorForwardVector() * 150);
			end_back_thickness = hit_front_thickness.Location;
			vDirectionLaunchVaulting = GetActorForwardVector();
			vDirectionLandedVaulting = start_back_thickness;

			LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_back_thickness, end_back_thickness, ECC_Vaulting, this, false,
				[&](FHitResult hit_back_thickness)
				{
					if (hit_back_thickness.GetActor() != hit_back_thickness.GetActor())
						return;

					mid_location = FVector::Dist(hit_front_thickness.ImpactPoint, hit_back_thickness.ImpactPoint) / 2;
					start_width = hit_back_thickness.ImpactPoint - (GetActorForwardVector() * mid_location);
					end_width = GetActorUpVector() * 1000 + start_width;

					HeightVaulting(start_width, end_width);
				}, 
				[&]() { } );
		},
		[&]() { } );
}

void ANeoStrifeCharacter::HeightVaulting(FVector start, FVector end)
{
	FVector start_height, end_height;
	FVector start_width, end_width;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Vaulting, this, false,
		[&](FHitResult hit_up_height)
		{
			start_height = hit_up_height.Location;
			end_height = UKismetMathLibrary::GetForwardVector(UKismetMathLibrary::MakeRotFromX(hit_up_height.Normal)) * 1000 + start;

			LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_height, end_height, ECC_Vaulting, this, false,
				[&](FHitResult hit_down_height)
				{
					start_width = (hit_down_height.TraceStart + hit_down_height.Location) / 2;
					end_width = start_width + GetActorRightVector() * 1000;
					fHeightVaulting = hit_down_height.Distance / 7;

					WidthVaulting(start_width, end_width);
				},
				[&]() { } );
		},
		[&]() { } );
}

void ANeoStrifeCharacter::WidthVaulting(FVector start, FVector end)
{
	FVector start_width_back, end_width_back;
	float radius = 75, half_height = 75;

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, end, radius, half_height, ECC_Vaulting, this, false,
		[&](FHitResult hit_left_width)
		{
			start_width_back = hit_left_width.Location;
			end_width_back = UKismetMathLibrary::GetForwardVector(UKismetMathLibrary::MakeRotFromX(hit_left_width.Normal)) * 1000 + start_width_back;

			LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start_width_back, end_width_back, radius, half_height, ECC_Vaulting, this, false,
				[&](FHitResult hit_right_width)
				{
					if (hit_left_width.GetActor() != hit_right_width.GetActor() && fHeightVaulting < 10)
						return;

					vDirectionVaulting = start;
					bIsCanVaulting = true;
				},
				[&]() { } );
		},
		[&]() { } );
}

void ANeoStrifeCharacter::BindLaunchVaulting(FVector value)
{
	TweenVaultingVelocity = UDBTweenFloat::DOFloat("BindVaultingVelocity", .2f, 1.5f, 2, EaseType::OutCubic, false);
	TweenVaultingVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindVaultingVelocityUpdate);
}

void ANeoStrifeCharacter::BindVaultingVelocityUpdate(float value)
{
	GetCharacterMovement()->Velocity = vDirectionLaunchVaulting * 300 * value;

	if (int(value) == 2)
	{
		TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", 1.0f, fHeightVaulting, 96.0f, EaseType::OutCubic, false);
		TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
		GetCharacterMovement()->GravityScale = 1;
		GetCapsuleComponent()->SetCapsuleRadius(55.0f);
		bIsCanVaulting = false;
	}
}

#pragma endregion

#pragma region Hook

void ANeoStrifeCharacter::BindHookVelocity(FVector value)
{
	InterfaceHUD->IChangeCrosshairHUD(DefaultCrosshair);
	TweenCameraPOV->DBTweenStop("BindCameraPOV");
	TweenPostProcess->DBTweenStop("BindPostProcess");
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .5f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::OutCubic, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
	GetCharacterMovement()->GravityScale = 1;
	eCurrentMovementMode = eeMovementMode::eFalling;
	vLocationHook = FVector::Zero();
	bIsCanHook = false;
	fDistanceHook = 0;
	TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 1, 0, EaseType::Linear, false);
	TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
}

void ANeoStrifeCharacter::BindHookPositionUpdate(FVector value)
{
	if (FVector::Dist(GetActorLocation(), vLocationHook) < 100)
	{
		TweenHookVelocity->DBTweenStop("HookVelocity");
		LaunchCharacter(vDirectionForwardHook * 1200 , true, true);
		BindHookVelocity(FVector::Zero());
		return;
	}

	GetCapsuleComponent()->SetWorldLocation(value);
}

void ANeoStrifeCharacter::Hook()
{
	FVector start = FirstPersonCameraComponent->GetComponentLocation() + FirstPersonCameraComponent->GetForwardVector() * 500;
	FVector end = FirstPersonCameraComponent->GetForwardVector() * 2000 + start;
	float max_distance = FVector::Dist(start, end);
	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, end, 80, 80, ECC_Visibility, this, false,
		[&](FHitResult hit)
		{
			if (!hit.GetActor()->ActorHasTag("Hook"))
				return;

			bIsCanHook = true;
			vLocationHook = hit.GetActor()->GetActorLocation();
			vDirectionUpHook = hit.GetActor()->GetActorUpVector();
			fDistanceHook = FMath::Clamp(hit.Distance / max_distance, 0.0f, 1.0f);
			InterfaceHUD->IChangeCrosshairHUD(HookCrosshair);
		},
		[&]()
		{
			bIsCanHook = false;
			vLocationHook = FVector::Zero();
			fDistanceHook = 0;
			InterfaceHUD->IChangeCrosshairHUD(DefaultCrosshair);
		}
	);
}

void ANeoStrifeCharacter::BindBlendablesUpdate(float value)
{
	PPBlendables->Array[0].Weight = value;
}

#pragma endregion

void ANeoStrifeCharacter::SwapCard(int condition)
{
	GetWorld()->GetTimerManager().ClearTimer(TimerFireRate);
	int count = lOwnCard.size();
	if (count == 0) return;
	bIsFiring = false;
	int positions = abs(condition);
	positions = positions % count;
	std::vector<FCardComponents> tempArray(count);

	switch (condition)
	{
		case -1:
			for (int i = 0; i < count - positions; ++i) 
				tempArray[i] = lOwnCard[positions + i];

			for (int i = count - positions; i < count; ++i) 
				tempArray[i] = lOwnCard[i - (count - positions)];
			break;
		case 1:
			for (int i = 0; i < positions; ++i)
				tempArray[i] = lOwnCard[count - positions + i];

			for (int i = positions; i < count; ++i)
				tempArray[i] = lOwnCard[i - positions];
			break;
		default:
			break;
	}

	for (int i = 0; i < count; ++i)
		lOwnCard[i] = tempArray[i];

}

void ANeoStrifeCharacter::IMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	FVector vector_right;

	if (bIsCanVaulting)
		return;

	switch (eCurrentMovementMode)
	{
		case eWallRun:
			return;
			break;
		case eSlide:
			if (!bIsSliding)
				return;
			vector_right = FVector::CrossProduct(vDirectionForwardSlide, GetActorUpVector());
			vDirectionSlide += vector_right * -MovementVector.X * .01f;
			return;
			break;
		case eZipline:
			return;
			break;
		case eHook:
			vRightInputHook = GetActorRightVector() * MovementVector.X * .5f;
			return;
			break;
		default:
			break;
	}

	AddMovementInput(GetActorRightVector(), MovementVector.X);
	AddMovementInput(GetActorForwardVector(), MovementVector.Y);
}

void ANeoStrifeCharacter::ILook(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ANeoStrifeCharacter::IJump()
{
	if (Vaulting())
		return;

	switch (eCurrentMovementMode)
	{
		case eWalk:
			Jump();
			break;
		case eWallRun:
			WallRunJump();
			break;
		case eSlide:
			if (bIsSliding && bIsCanJumpSliding)
			{
				TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .2f, 1, 0, EaseType::Linear, false);
				TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
				TweenSlideVelocity->DBTweenStop("BindSlideVelocity");
				TweenSlideEnd->DBTweenStop("BindSlideEnd");
				TweenSlideCamera->DBTweenStop("BindSlideCamera");
				TweenCameraPOV->DBTweenStop("BindCameraPOV");
				TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .3f, 48.0f, 96.0f, EaseType::OutCubic, false);
				TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
				TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
				TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
				eCurrentMovementMode = eeMovementMode::eWalk;
				bIsCanStandSlide = true;
				bIsCanForwardSlide = true;
				bIsReverseSlide = false;
				GetCharacterMovement()->Velocity = FVector::Zero();
				LaunchCharacter(GetActorUpVector() * 700 + GetActorForwardVector() * 900, true, true);
			}
			break;
		case eZipline:
			UnZiplineProcess();
			LaunchCharacter(GetActorUpVector() * GetCharacterMovement()->JumpZVelocity, false, false);
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::IAttack()
{
	if (bIsDisableCard || bIsDeflecting) return;

	if (lOwnCard.empty())
		return;

	if (bIsFiring)
	{
		if (!GetWorld()->GetTimerManager().IsTimerActive(TimerFireRate)) 
			GetWorld()->GetTimerManager().SetTimer(TimerFireRate, [this]() 
				{
					bIsFiring = false; 
					if (bIsCanFiring) return;
					bIsCanFiring = lOwnCard[0].card_attack_type == eCardAttackType::eAttackContinues ? true : false;
				}, 
				lOwnCard[0].card_attack_rate, false
		);

		return;
	}

	if (!bIsCanFiring) return;

	bIsFiring = true;
	bIsCanFiring = false;
	LibraryCard::LibraryCardUse(GetWorld(), lOwnCard[0]);
	float random = FMath::RandRange(-20, 20);
	
	switch (lOwnCard[0].card_type)
	{
		case eCardType::eCardAbilityHealth:
			InterfaceHUD->IDisplayingHealthHUD(CharacterComponent->GetComponentCategory(eComponentHealth), IncreaseHealth);
			break;
		case eCardType::eCardAbilityStamina:
			UE_LOG(LogTemp, Warning, TEXT("%f"), CharacterComponent->GetComponentCategory(eComponentStamina));
			InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
			break;
		case eCardType::eCardWeaponMele:
			PaperFlipbookComponent->SetRelativeRotation(FRotator(random, 90, 0));
			PaperFlipbookComponent->SetFlipbook(lOwnCard[0].card_flipbook_effect);
			PaperFlipbookComponent->PlayFromStart();
			break;
		default:
			break;
	}

	lOwnCard[0].card_durability -= 1;

	LibraryFunction::LibraryCameraShake(UGameplayStatics::GetPlayerController(GetWorld(), 0)->PlayerCameraManager, CameraShakeAttack);
	InterfaceHUD->IDisplayingAttackEffectHUD(lOwnCard[0].card_type, AttackCondition);
	
	if (lOwnCard[0].card_durability <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerFireRate);
		bIsFiring = false;
		lOwnCard.erase(lOwnCard.begin() + 0);
	}

	//InterfaceHUD->IDisplayingCardHUD(&lOwnCard, LineAttack);
}

void ANeoStrifeCharacter::IUnAttack()
{
	if (lOwnCard.empty())
		return;

	if (lOwnCard[0].card_attack_type == eCardAttackType::eAttackOnce)
	{
		bIsCanFiring = true;
		return;
	}

	if (!bIsFiring)
	{
		bIsCanFiring = true;
		return;
	}
}

void ANeoStrifeCharacter::ISwitch(const FInputActionValue& Value)
{
	if (lOwnCard.empty() || lOwnCard.size() == 1)
		return;

	bIsCanFiring = true;
	float iSwap = Value.Get<float>();
	SwapCard((int)iSwap);
	//InterfaceHUD->IDisplayingCardHUD(&lOwnCard, LineAttack);
}

void ANeoStrifeCharacter::IDeflect()
{
	if (lOwnCard.empty() || bIsFiring || bIsDisableCard) return;
	bIsDeflecting = true;
	if (!LibraryCard::LibraryCardDeflect(GetWorld(), lOwnCard[0], CharacterComponent))
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(TimerIncreaseStamina))
			GetWorld()->GetTimerManager().ClearTimer(TimerIncreaseStamina);

		GetWorld()->GetTimerManager().SetTimer(TimerIncreaseStamina, [this]()
			{
				if (CharacterComponent->GetComponentCategory(eComponentStamina) >= 3)
				{
					GetWorld()->GetTimerManager().ClearTimer(TimerIncreaseStamina);
					CharacterComponent->SetComponentDecrease(eComponentStamina, CharacterComponent->GetComponentCategory(eComponentStamina), eNoneCC, 0);
					CharacterComponent->SetComponentIncrease(eComponentStamina, 3);
					return;
				}

				CharacterComponent->SetComponentIncrease(eComponentStamina, .2f);
				InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
			}, 1.5f, true, 2);

		return;
	}

	LibraryFunction::LibraryCameraShake(UGameplayStatics::GetPlayerController(GetWorld(), 0)->PlayerCameraManager, CameraShakeDeflect);

	CharacterComponent->SetComponentDecrease(eComponentStamina, .2, eNoneCC, 0);
	InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
	InterfaceHUD->IDisplayingSplashHUD();
	InterfaceHUD->IDisplayingAttackEffectHUD(lOwnCard[0].card_type, DeflectCondition);
}

void ANeoStrifeCharacter::IUnDeflect()
{
	bIsDeflecting = false;
	//InterfaceHUD->IDisplayingCardHUD(&lOwnCard, LineAttack);
}

void ANeoStrifeCharacter::ICardGacha()
{
	if (lOwnCard.empty()) return;

	switch (lOwnCard[0].card_type)
	{
		case eCardType::eCardWeaponMele:
			//InterfaceHUD->IDisplayingCardHUD(&lOwnCard, LineDeflect);
			break;
		case eCardType::eCardWeaponPistol:
			UE_LOG(LogTemp, Warning, TEXT("CardStamina"));
			break;
		case eCardType::eCardWeaponRifle:
			UE_LOG(LogTemp, Warning, TEXT("CardFreeze"));
			break;
		case eCardType::eCardWeaponShotgun:
			UE_LOG(LogTemp, Warning, TEXT("CardSlowMotion"));
			break;
		case eCardType::eCardWeaponSniper:
			UE_LOG(LogTemp, Warning, TEXT("CardHealth"));
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::ISlide()
{
	if (eCurrentMovementMode == eeMovementMode::eSlide || CharacterComponent->GetComponentCategory(eComponentStamina) < 1)
		return;

	FVector start = GetActorLocation();
	FVector end = GetActorForwardVector() * 200 + start;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[this](FHitResult hit) {},
		[this]()
		{
			Slide();
		}
	);
}

void ANeoStrifeCharacter::IDash()
{
	if (GetCharacterMovement()->Velocity.Length() < 500 || eCurrentMovementMode != eeMovementMode::eWalk || 
		GetCharacterMovement()->Velocity.Length() > 800 || CharacterComponent->GetComponentCategory(eComponentStamina) < 1)
		return;

	PPBlendables->Array[0].Weight = 1;
	eCurrentMovementMode = eeMovementMode::eDash;
	CharacterComponent->SetComponentDecrease(eComponentStamina, 1, eNoneCC, 0);
	InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
	TweenDashVelocity = UDBTweenFloat::DOFloat("BindDashVelocity", .2f, 0, 1, EaseType::OutCubic, false);
	TweenDashVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindDash);
	TweenDashVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindEndDash);

	if (GetWorld()->GetTimerManager().IsTimerActive(TimerIncreaseStamina))
		GetWorld()->GetTimerManager().ClearTimer(TimerIncreaseStamina);

	GetWorld()->GetTimerManager().SetTimer(TimerIncreaseStamina, [this]()
		{
			if (CharacterComponent->GetComponentCategory(eComponentStamina) >= 3)
			{
				GetWorld()->GetTimerManager().ClearTimer(TimerIncreaseStamina);
				CharacterComponent->SetComponentDecrease(eComponentStamina, CharacterComponent->GetComponentCategory(eComponentStamina), eNoneCC, 0);
				CharacterComponent->SetComponentIncrease(eComponentStamina, 3);
				return;
			}

			CharacterComponent->SetComponentIncrease(eComponentStamina, .2f);
			InterfaceHUD->IDisplayingStaminaHUD((CharacterComponent->GetComponentCategory(eComponentStamina) / 3) * .99f);
		}, 1.5f, true, 2
	);
}

void ANeoStrifeCharacter::IKick()
{
	FVector start, end;

	switch (eCurrentMovementMode)
	{
		case eWalk:
			break;
		case eFalling:
			break;
		case eSlide:
			start = GetActorLocation();
			end = vDirectionSlide * 120 + start;

			LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
				[this](FHitResult hit)
				{
					if (bIsCanStandSlide && !bIsSliding)
						SlideReverse();
				},
				[this](){ }
			);
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::IThrow()
{
	if (lOwnCard.empty())// || bIsDisableCard)
		return;

	/*lOwnCard.erase(lOwnCard.begin() + 0);
	InterfaceHUD->IDisplayingCardHUD(lOwnCard, LineAttack);*/
}

void ANeoStrifeCharacter::IHook()
{
	if (bDoOnceHook)
		return;

	if ((eCurrentMovementMode == eeMovementMode::eWalk || eCurrentMovementMode == eeMovementMode::eFalling) && bIsCanHook)
	{
		bDoOnceHook = true;
		TweenCameraPOV->DBTweenStop("BindCameraPOV");
		TweenPostProcess = UDBTweenFloat::DOFloat("BindPostProcess", .3f, 0, 1, EaseType::Linear, false);
		TweenPostProcess->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindBlendablesUpdate);
		vDirectionForwardHook = FirstPersonCameraComponent->GetForwardVector();
		TweenHookVelocity = UDBTweenVector3D::DOVector3D("HookVelocity", 1.5f * fDistanceHook, GetActorLocation(), vLocationHook, EaseType::InOutQuad, false);
		TweenHookVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindHookPositionUpdate);
		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 100/*90*/, EaseType::OutCubic, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		GetCharacterMovement()->GravityScale = 0;
		eCurrentMovementMode = eeMovementMode::eHook;
	}
}

void ANeoStrifeCharacter::IUnHook()
{
	bDoOnceHook = false;
	if (eCurrentMovementMode != eeMovementMode::eHook)
		return;

	TweenHookVelocity->DBTweenStop("HookVelocity");
	LaunchCharacter(vDirectionForwardHook * 1200, true, true);
	BindHookVelocity(FVector::Zero());
}

void ANeoStrifeCharacter::IAddCard(FCardComponents card)
{
	//if (lOwnCard.size() > iLengthCard)
	//	return;

	//for (int i = 0; i < lOwnCard.size(); i++)
	//{
	//	if (lOwnCard[i].card_name == card.card_name) 
	//	{
	//		lOwnCard[i].card_durability += card.card_durability;
	//		InterfaceHUD->IDisplayingCardHUD(lOwnCard, LineAttack);
	//		return;
	//	}
	//}

	//lOwnCard.push_back(card);
	//InterfaceHUD->IDisplayingCardHUD(lOwnCard, LineAttack);
}
