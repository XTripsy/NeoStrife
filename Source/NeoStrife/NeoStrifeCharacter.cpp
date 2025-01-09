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

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

ANeoStrifeCharacter::ANeoStrifeCharacter()
{
	Tags.Add(FName("Character"));

	eCurrentMovementMode = eMovementMode::eWalk;

	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	GetCapsuleComponent()->SetUseCCD(true);

	GetCharacterMovement()->AirControl = 15.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 10;

	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
	FirstPersonCameraComponent->SetRelativeLocation(FVector(-10.f, 0.f, 60.f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;

	CharacterComponent = CreateDefaultSubobject<UCharacterComponent>(TEXT("CharacterComponent"));
	CharacterComponent->RegisterComponent();
	CharacterComponent->SetComponentIncrease(eComponentHealth, 100);
	CharacterComponent->SetComponentIncrease(eComponentStamina, 100);

	fSpeedWallRun = 1000.0f;
	fSpeedSlide = 700.0f;
	fSpeedZipline = 1000.0f;
	GetCharacterMovement()->MaxWalkSpeed = 630.0f;
	GetCharacterMovement()->JumpZVelocity = 420*1.1f;

	iLengthCard = 5;
}

void ANeoStrifeCharacter::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("ECC_Hook (GameTraceChannel1): %d"), ECC_GameTraceChannel1);
	InterfaceHUD = Cast<IInterfaceHUD>(UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetHUD());
}

void ANeoStrifeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector start, end;
	float length;

	switch (eCurrentMovementMode)
	{
		case eNone:
			break;
		case eWalk:
			Zipline();
			Sliding();
			Hook();
			break;
		case eFalling:
			WallStepDown();
			WallRun();
			Hook();
			break;
		case eWallRun:
			WallRun();
			break;
		case eSlide:
			#pragma region Slide

			length = bIsCanStandSlide ? 100 : 150;
			start = GetActorLocation();
			end = vDirectionForwardSlide * length + start;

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
						bIsReverseSlide = true;
						TweenSlideVelocity->DBTweenStop("BindSlideVelocity");
						TweenSlideEnd->DBTweenStop("BindSlideEnd");
						TweenSlideCamera->DBTweenStop("BindSlideCamera");
						TweenCameraPOV->DBTweenStop("BindCameraPOV");
						TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .3f, 48.0f, 96.0f, EaseType::OutCubic, false);
						TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
						TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
						TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
						eCurrentMovementMode = eMovementMode::eWalk;
						bIsCanStandSlide = true;
						bIsCanForwardSlide = true;
						bIsReverseSlide = false;
					}
				},
				[this]()
				{

				}
			);

			start = GetActorLocation() + GetActorForwardVector() * 85;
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

			#pragma endregion
			break;
		case eDash:
			UE_LOG(LogTemp, Warning, TEXT("Dash"));
			break;
		case eZipline:
			Zipline();
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	GetCharacterMovement()->AirControl = 15.0f;
	GetCharacterMovement()->GravityScale = 1;
	GetCharacterMovement()->SetWalkableFloorAngle(44);
}

void ANeoStrifeCharacter::OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PreviousMovementMode, PreviousCustomMode);

	switch (GetCharacterMovement()->MovementMode)
	{
		case MOVE_None:
			break;
		case MOVE_Walking:

			if (eCurrentMovementMode == eMovementMode::eFalling)
				eCurrentMovementMode = eMovementMode::eWalk;

			if (eCurrentMovementMode == eMovementMode::eWallRun)
			{
				UnWallRunProcess();
				eCurrentMovementMode = eMovementMode::eWalk;
			}

			break;
		case MOVE_Falling:

			if (eCurrentMovementMode == eMovementMode::eWallRun || eCurrentMovementMode == eMovementMode::eZipline || 
				eCurrentMovementMode == eMovementMode::eSlide || eCurrentMovementMode == eMovementMode::eHook)
				return;

			eCurrentMovementMode = eMovementMode::eFalling;

			break;
		default:
			break;
	}
}

#pragma region Wall Run

void ANeoStrifeCharacter::WallStepDown()
{
	FVector start = GetActorLocation();
	FVector end = GetActorUpVector() * -150 + start;
	FVector cross_up;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[&](FHitResult hit)
		{
			if (!hit.GetActor()->ActorHasTag("WallStepDown"))
				return;

			cross_up = FVector::CrossProduct(-hit.GetActor()->GetActorForwardVector(), hit.Normal).GetSafeNormal() * -150.0f;
			GetCharacterMovement()->GravityScale = 0;
			GetCharacterMovement()->SetWalkableFloorAngle(75);
			GetCharacterMovement()->Velocity = FVector(GetCharacterMovement()->Velocity.X, cross_up.Y, cross_up.Z);
			GetCharacterMovement()->AirControl = 5.0f;
		},
		[this]()
		{
			GetCharacterMovement()->GravityScale = 1;
			GetCharacterMovement()->SetWalkableFloorAngle(44);
			GetCharacterMovement()->AirControl = 15.0f;
		}
	);
}

void ANeoStrifeCharacter::WallRun()
{
	FVector start = GetActorLocation();
	float radius = 60.0f;
	float half_height = 80.0f;

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, start, radius, half_height, ECC_Visibility, this, false,
		[this](FHitResult hit)
		{
			if (GetCharacterMovement()->Velocity.Z > 0)
				return;

			fDirectionWallRunCamera = FVector::DotProduct(hit.Normal.GetSafeNormal(), GetActorRightVector());
			fDirectionWallRunCamera = FMathf::Clamp(fDirectionWallRunCamera, -1, 1);


			float direction_check = FVector::DotProduct(hit.GetActor()->GetActorForwardVector(), FirstPersonCameraComponent->GetForwardVector());

			if ((direction_check > -.9f && direction_check < .9f) && eCurrentMovementMode != eMovementMode::eWallRun)
				return;

			if (!hit.GetActor()->ActorHasTag("WallRun") || GetCharacterMovement()->Velocity.Length() < 200)
			{
				UnWallRunProcess();
				eCurrentMovementMode = eMovementMode::eWalk;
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
		eCurrentMovementMode = eMovementMode::eWallRun;
		fDirectionWallRun = FVector::DotProduct(hit.GetActor()->GetActorForwardVector(), FirstPersonCameraComponent->GetForwardVector()) > 0 ? 1 : -1;
		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .2f, 90, 110, EaseType::Linear, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		GetCharacterMovement()->Velocity = hit.GetActor()->GetActorForwardVector() * fSpeedWallRun * fDirectionWallRun;
		GetCharacterMovement()->SetPlaneConstraintEnabled(true);
		GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0, 0, 1));
		GetCharacterMovement()->AirControl = 0.0f;
		GetCharacterMovement()->GravityScale = 0.0f;
	}

	TweenWallRunCamera = UDBTweenFloat::DOFloat("BindWallRunCamera", .2f, control_rotation.Roll, fDirectionWallRunCamera * 10, EaseType::Linear, false);
	TweenWallRunCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindWallRunCamera);
}

void ANeoStrifeCharacter::UnWallRunProcess()
{
	if (eCurrentMovementMode != eMovementMode::eWallRun) 
		return;

	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .7f, 110, 90, EaseType::Linear, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);

	TweenWallRunCamera = UDBTweenFloat::DOFloat("BindWallRunCamera", .7f, fDirectionWallRunCamera * 10, 0, EaseType::Linear, false);
	TweenWallRunCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindWallRunCamera);

	GetCharacterMovement()->SetPlaneConstraintEnabled(false);
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0, 0, 0));
	GetCharacterMovement()->GravityScale = 1.0f;
	GetCharacterMovement()->AirControl = 2.5f;

	bDoOnceWallRun = false;
	eCurrentMovementMode = eMovementMode::eFalling;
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
		[this]()
		{

		}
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

void ANeoStrifeCharacter::Slide()
{
	if (GetCharacterMovement()->Velocity.Length() < 250 || eCurrentMovementMode != eMovementMode::eWalk)
		return;

	vDirectionSlide = GetActorForwardVector();
	vDirectionForwardSlide = vDirectionSlide;
	TweenSlideVelocity = UDBTweenFloat::DOFloat("BindSlideVelocity", 1.0f, 1, 2, EaseType::OutCubic, false);
	TweenSlideVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideVelocityUpdate);
	TweenSlideVelocity->OnFirst.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
	TweenSlideVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
}

void ANeoStrifeCharacter::Sliding()
{
	FVector start = GetActorLocation();
	FVector end = GetActorUpVector() * -1000 + start;
	float deg;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[&](FHitResult hit)
		{
			deg = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(hit.ImpactNormal, GetActorForwardVector())));

			if (deg < 90 && hit.GetActor()->ActorHasTag("Sliding"))
			{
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
		[this]()
		{

		}
	);
}

void ANeoStrifeCharacter::SlideEnd()
{
	TweenSlideEnd = UDBTweenFloat::DOFloat("BindSlideEnd", .3f, 2.0f, 1.0f, EaseType::InQuart, false);
	TweenSlideEnd->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideEndUpdate);
	TweenSlideEnd->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideEndOnce);
	TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .3f, 48.0f, 96.0f, EaseType::OutCubic, false);
	TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
}

void ANeoStrifeCharacter::SlideCantStand()
{
	TweenSlideVelocity = UDBTweenFloat::DOFloat("BindSlideVelocity", .1f, 2, 2, EaseType::Linear, false);
	TweenSlideVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideVelocityUpdate);
	TweenSlideVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideOnce);
}

void ANeoStrifeCharacter::SlideReverse()
{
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
				[this]()
				{

				}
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
	eCurrentMovementMode = eMovementMode::eWalk;
}

void ANeoStrifeCharacter::BindSlideVelocityUpdate(float value)
{
	FVector start = GetActorUpVector() * 50 + GetActorLocation();
	float half_height = 55.0f, radius = 48.0f;

	eCurrentMovementMode = eMovementMode::eSlide;
	GetCharacterMovement()->Velocity = vDirectionSlide * value * fSpeedSlide + FVector(0, 0, -980.0f);

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, start, radius, half_height, ECC_Visibility, this, false,
		[&](FHitResult hit) { bIsCanStandSlide = false; }, [&]() { bIsCanStandSlide = true; } );

	start = GetActorLocation();
	FVector end = GetActorUpVector() * -1000 + start;
	float deg;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[&](FHitResult hit)
		{
			deg = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(hit.ImpactNormal, GetActorForwardVector())));

			if (deg < 90 && hit.GetActor()->ActorHasTag("Sliding"))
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

void ANeoStrifeCharacter::BindDash(float value)
{
	GetCharacterMovement()->Velocity = GetCharacterMovement()->Velocity.GetSafeNormal() * 3500 * value + GetActorUpVector() * -480.0f;
}

#pragma region Zipline

void ANeoStrifeCharacter::Zipline()
{
	FVector start = GetActorLocation() - GetActorUpVector() * 75.0f;
	FVector end = start;
	float radius = 50.0f;

	LibraryFunction::LibrarySphereTraceByChannel(GetWorld(), start, end, radius, ECC_Visibility, this, false,
		[this](FHitResult hit)
		{
			if (!hit.GetActor()->ActorHasTag("Zipline"))
				return;
			
			OnZiplineProcess(hit);
		},
		[this]()
		{

		}
	);
}

void ANeoStrifeCharacter::OnZiplineProcess(FHitResult hit)
{
	FVector world_location = GetCapsuleComponent()->GetComponentLocation();

	if (!bDoOnceZipline)
	{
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

		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .4f, 90, 125, EaseType::Linear, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .4f, 96.0f, 66.0f, EaseType::OutCubic, false);
		TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
		TweenZiplinePosition = UDBTweenVector3D::DOVector3D("ZiplinePosition", .1f, world_location, spline_point_location, EaseType::Linear, false);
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
		eCurrentMovementMode = eMovementMode::eFalling;
		TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .4f, 125, 90, EaseType::Linear, false);
		TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
		TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .4f, 66.0f, 96.0f, EaseType::OutCubic, false);
		TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
	}
	else
	{
		eCurrentMovementMode = eMovementMode::eZipline;
		GetCharacterMovement()->Velocity = FMath::VInterpTo(GetCharacterMovement()->Velocity, spline_direction * fSpeedZipline * iDirectionZipline, GetWorld()->GetDeltaSeconds(), 100.0f);
	}
}

void ANeoStrifeCharacter::UnZiplineProcess()
{
	GetCharacterMovement()->Velocity = GetCharacterMovement()->Velocity/2;
	bDoOnceZipline = false;
	eCurrentMovementMode = eMovementMode::eFalling;
	TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .85f, 125, 90, EaseType::Linear, false);
	TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
	TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .85f, 66.0f, 96.0f, EaseType::OutCubic, false);
	TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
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

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_front_thickness, end_front_thickness, ECC_Visibility, this, false,
		[&](FHitResult hit_front_thickness)
		{
			if (!hit_front_thickness.GetActor()->ActorHasTag("Vaulting"))
				return;

			start_back_thickness = hit_front_thickness.Location + (GetActorForwardVector() * 150);
			end_back_thickness = hit_front_thickness.Location;
			vDirectionLaunchVaulting = GetActorForwardVector();
			vDirectionLandedVaulting = start_back_thickness;

			LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_back_thickness, end_back_thickness, ECC_Visibility, this, false,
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

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[&](FHitResult hit_up_height)
		{
			start_height = hit_up_height.Location;
			end_height = UKismetMathLibrary::GetForwardVector(UKismetMathLibrary::MakeRotFromX(hit_up_height.Normal)) * 1000 + start;

			LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start_height, end_height, ECC_Visibility, this, false,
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

	LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start, end, radius, half_height, ECC_Visibility, this, false,
		[&](FHitResult hit_left_width)
		{
			start_width_back = hit_left_width.Location;
			end_width_back = UKismetMathLibrary::GetForwardVector(UKismetMathLibrary::MakeRotFromX(hit_left_width.Normal)) * 1000 + start_width_back;

			LibraryFunction::LibraryCapsuleTraceByChannel(GetWorld(), start_width_back, end_width_back, radius, half_height, ECC_Visibility, this, false,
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

	switch (int(value))
	{
		case 1:
			break;
		case 2:
			TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", 1.0f, fHeightVaulting, 96.0f, EaseType::OutCubic, false);
			TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
			GetCharacterMovement()->GravityScale = 1;
			GetCapsuleComponent()->SetCapsuleRadius(55.0f);
			bIsCanVaulting = false;
			break;
		default:
			break;
	}
}


#pragma endregion

#pragma region Hook

void ANeoStrifeCharacter::BindHookVelocity(FVector value)
{
	LaunchCharacter(vDirectionUpHook * 50, true, true);
	GetCharacterMovement()->GravityScale = 1;
	eCurrentMovementMode = eMovementMode::eFalling;
	vLocationHook = FVector::Zero();
	bIsCanHook = false;
	fDistanceHook = 0;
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
		},
		[&]()
		{
			bIsCanHook = false;
			vLocationHook = FVector::Zero();
			fDistanceHook = 0;
		}
	);
}

#pragma endregion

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
				TweenSlideVelocity->DBTweenStop("BindSlideVelocity");
				TweenSlideEnd->DBTweenStop("BindSlideEnd");
				TweenSlideCamera->DBTweenStop("BindSlideCamera");
				TweenCameraPOV->DBTweenStop("BindCameraPOV");
				TweenSlideCamera = UDBTweenFloat::DOFloat("BindSlideCamera", .3f, 48.0f, 96.0f, EaseType::OutCubic, false);
				TweenSlideCamera->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindSlideCameraUpdate);
				TweenCameraPOV = UDBTweenFloat::DOFloat("BindCameraPOV", .3f, FirstPersonCameraComponent->FieldOfView, 90, EaseType::Linear, false);
				TweenCameraPOV->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindCameraPOV);
				eCurrentMovementMode = eMovementMode::eWalk;
				bIsCanStandSlide = true;
				bIsCanForwardSlide = true;
				bIsReverseSlide = false;
				LaunchCharacter(GetActorUpVector() * 1700, false, false);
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
	if (lOwnCard.empty())
		return;

	LibraryCard::LibraryCardUse(lOwnCard[iIndexOwnCard], GetWorld());
	
	lOwnCard[iIndexOwnCard].card_durability -= 1;

	if (lOwnCard[iIndexOwnCard].card_durability <= 0)
	{
		lOwnCard.erase(lOwnCard.begin() + iIndexOwnCard);
		iIndexOwnCard = lOwnCard.size()-1;

		if (iIndexOwnCard < 0)
		{
			iIndexOwnCard = 0;
			InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);
			return;
		}
	}

	InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);

	UE_LOG(LogTemp, Error, TEXT("durability card : %i"), lOwnCard[iIndexOwnCard].card_durability);
}

void ANeoStrifeCharacter::ISwitch(const FInputActionValue& Value)
{
	if (lOwnCard.empty() || lOwnCard.size() == 1)
		return;

	float fSwitch = -Value.Get<float>();

	iIndexSwitchCard += (int)fSwitch;
	iIndexOwnCard = FMath::Abs(static_cast<int64>(iIndexSwitchCard % lOwnCard.size()));

	InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);
}

void ANeoStrifeCharacter::ISlide()
{
	if (eCurrentMovementMode == eMovementMode::eSlide)
		return;

	FVector start = GetActorLocation();
	FVector end = GetActorForwardVector() * 200 + start;

	LibraryFunction::LibraryLineTraceByChannel(GetWorld(), start, end, ECC_Visibility, this, false,
		[this](FHitResult hit)
		{

		},
		[this]()
		{
			Slide();
		}
	);
}

void ANeoStrifeCharacter::IDash()
{
	if (GetCharacterMovement()->Velocity.Length() < 500 || eCurrentMovementMode != eMovementMode::eWalk)
		return;

	eCurrentMovementMode = eMovementMode::eDash;
	TweenDashVelocity = UDBTweenFloat::DOFloat("BindDashVelocity", .15f, 0, 1, EaseType::OutCubic, false);
	TweenDashVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindDash);
	eCurrentMovementMode = eMovementMode::eWalk;
}

void ANeoStrifeCharacter::IKick()
{
	FVector start, end;

	switch (eCurrentMovementMode)
	{
		case eNone:
			break;
		case eWalk:
			break;
		case eFalling:
			break;
		case eWallRun:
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
				[this]()
				{

				}
			);

			break;
		case eDash:
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::IThrow()
{
	if (lOwnCard.empty())
		return;

	lOwnCard.erase(lOwnCard.begin() + iIndexOwnCard);
	iIndexOwnCard = lOwnCard.size() - 1;

	if (iIndexOwnCard < 0)
	{
		iIndexOwnCard = 0;
		InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);
		return;
	}

	InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);
}

void ANeoStrifeCharacter::IHook()
{
	switch (eCurrentMovementMode)
	{
		case eNone:
			break;
		case eWalk:
			if (!bIsCanHook)
				return;

			TweenHookVelocity = UDBTweenVector3D::DOVector3D("HookVelocity", 1.5f * fDistanceHook, GetActorLocation(), vLocationHook, EaseType::InOutQuad, false);
			TweenHookVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindZiplinePositionUpdate);
			TweenHookVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindHookVelocity);
			GetCharacterMovement()->GravityScale = 0;
			eCurrentMovementMode = eMovementMode::eHook;
			break;
		case eFalling:
			if (!bIsCanHook)
				return;

			TweenHookVelocity = UDBTweenVector3D::DOVector3D("HookVelocity", 1.5f * fDistanceHook, GetActorLocation(), vLocationHook, EaseType::InOutQuad, false);
			TweenHookVelocity->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindZiplinePositionUpdate);
			TweenHookVelocity->OnComplete.AddUniqueDynamic(this, &ANeoStrifeCharacter::BindHookVelocity);
			GetCharacterMovement()->GravityScale = 0;
			eCurrentMovementMode = eMovementMode::eHook;
			break;
		default:
			break;
	}
}

void ANeoStrifeCharacter::IAddCard(FCardComponents card)
{
	if (lOwnCard.size() > iLengthCard)
		return;

	if (lOwnCard.empty())
	{
		lOwnCard.push_back(card);
		InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);
		return;
	}

	for (int i = 0; i < lOwnCard.size(); i++)
	{
		if (lOwnCard[i].card_type == card.card_type)
		{
			lOwnCard[i].card_durability += card.card_durability;
			InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);
			UE_LOG(LogTemp, Error, TEXT("durability card :%i"), lOwnCard[i].card_durability);
			return;
		}
	}

	lOwnCard.push_back(card);
	InterfaceHUD->IChangeCardHUD(lOwnCard, iIndexOwnCard);

	UE_LOG(LogTemp, Error, TEXT("card size : %i"), lOwnCard.size());
}
