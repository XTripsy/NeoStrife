// Fill out your copyright notice in the Description page of Project Settings.


#include "NeoStrifeHUD.h"
#include "Blueprint/WidgetTree.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Kismet/GameplayStatics.h"

ANeoStrifeHUD::ANeoStrifeHUD()
{
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_card_attacking(TEXT("/Game/Curve/cFloat_TweenCardAttacking"));
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_health_show(TEXT("/Game/Curve/cFloat_TweenHealthShow"));
	static ConstructorHelpers::FObjectFinder<UCurveFloat> curve_tween_health_hide(TEXT("/Game/Curve/cFloat_TweenHealthHide"));
	CurveTweenCardAttacking = curve_tween_card_attacking.Object;
	CurveTweenHealthShow = curve_tween_health_show.Object;
	CurveTweenHealthHide = curve_tween_health_hide.Object;

	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_default_crosshair(TEXT("/Game/Widget/Texture/DefaultCrosshair"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_hook_crosshair(TEXT("/Game/Widget/Texture/HookCrosshair"));
	Crosshairs.Add(texture_default_crosshair.Object);
	Crosshairs.Add(texture_hook_crosshair.Object);

	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_rifle_crosshair(TEXT("/Game/Widget/Texture/RifleCrosshairLine"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_sword_crosshair(TEXT("/Game/Widget/Texture/SwordCrosshairLine"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_ability_crosshair(TEXT("/Game/Widget/Texture/AbilityCrosshairLine"));
	CrosshairsLine.Add(texture_rifle_crosshair.Object);
	CrosshairsLine.Add(texture_sword_crosshair.Object);
	CrosshairsLine.Add(texture_ability_crosshair.Object);

	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_idle(TEXT("/Game/Widget/Texture/Idle"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_run(TEXT("/Game/Widget/Texture/Run"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_falling(TEXT("/Game/Widget/Texture/Falling"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_jump(TEXT("/Game/Widget/Texture/Jump"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_wallRun(TEXT("/Game/Widget/Texture/WallRun"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_slide(TEXT("/Game/Widget/Texture/Slide"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_hook(TEXT("/Game/Widget/Texture/Hook"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_vault(TEXT("/Game/Widget/Texture/Vault"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_zipline(TEXT("/Game/Widget/Texture/Zipline"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_movement_dash(TEXT("/Game/Widget/Texture/Dash"));
	Movements.Add(texture_movement_idle.Object);
	Movements.Add(texture_movement_run.Object);
	Movements.Add(texture_movement_falling.Object);
	Movements.Add(texture_movement_jump.Object);
	Movements.Add(texture_movement_wallRun.Object);
	Movements.Add(texture_movement_slide.Object);
	Movements.Add(texture_movement_hook.Object);
	Movements.Add(texture_movement_vault.Object);
	Movements.Add(texture_movement_zipline.Object);
	Movements.Add(texture_movement_dash.Object);

	ProfileTrasform.Translation = FVector2D(0.0f, 250.0f);
	ProfileTrasform.Scale = FVector2D(1.0f, 1.0f);
	ProfileTrasform.Shear = FVector2D::Zero();
	ProfileTrasform.Angle = 0;
}

void ANeoStrifeHUD::BeginPlay()
{
	Super::BeginPlay();

	APlayer = UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetPawn();

	WidgetClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/WBP_Character.WBP_Character_C")));
	WidgetBlipClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Bilp.WCBP_Bilp_C")));
	WidgetCharacter = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);
	WidgetCharacter->AddToViewport();

	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_1"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_2"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_3"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_4"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_5"))));

	WidgetCharacterHealths.Add(Cast<UWidget>(WidgetCharacter->WidgetTree->FindWidget(FName("Heart_3"))));
	WidgetCharacterHealths.Add(Cast<UWidget>(WidgetCharacter->WidgetTree->FindWidget(FName("Heart_2"))));
	WidgetCharacterHealths.Add(Cast<UWidget>(WidgetCharacter->WidgetTree->FindWidget(FName("Heart_1"))));

	WidgetCharacterBloodSplatter.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("BloodSplatter"))));
	WidgetCharacterBloodSplatter.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Blood"))));
	WidgetCharacterBloodSplatter[0]->SetOpacity(0);
	WidgetCharacterBloodSplatter[1]->SetOpacity(0);

	WidgetCharacterFloatingPanel = Cast<UWidget>(WidgetCharacter->WidgetTree->FindWidget(FName("FloatingPanel")));
	WidgetCharacterRadarPanel = Cast<UCanvasPanel>(WidgetCharacter->WidgetTree->FindWidget(FName("RadarPanel")));
	WidgetCharacterCrosshair = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Crosshair")));
	WidgetCharacterCrosshairLine = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CrosshairLine")));
	WidgetCharacterProfile = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Profile")));
	WidgetCharacterMovementDisplay = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("MovementDisplay")));
	WidgetCharacterCardsTextDurability = Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardDurabilityText")));
	WidgetCharacterDisable = Cast<UWidget>(WidgetCharacter->WidgetTree->FindWidget(FName("AttackDisable")));
	WidgetCharacterStamina = Cast<UProgressBar>(WidgetCharacter->WidgetTree->FindWidget(FName("Stamina")));

	for (size_t i = 0; i < 5; i++)
	{
		WidgetCharacterCardsTexture[i]->SetVisibility(ESlateVisibility::Hidden);
	}

	for (int i = 0; i < 1; i++)
	{
		WidgetBlip = CreateWidget<UUserWidget>(GetWorld(), WidgetBlipClass);
		WidgetEnemy.Add(WidgetBlip);
	}

	GetWorld()->GetTimerManager().SetTimer(RadarTimer, this, &ANeoStrifeHUD::Radar, .02f, true);

}

void ANeoStrifeHUD::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	/*float time = GetWorld()->GetTimeSeconds();
	UE_LOG(LogTemp, Error, TEXT("time %f"), time);*/
}

void ANeoStrifeHUD::BindBloodSplatterUpdate(float value)
{
	WidgetCharacterBloodSplatter[0]->SetOpacity(value);
}

void ANeoStrifeHUD::BindProfileTrasformUpdate(float value)
{
	ProfileTrasform.Translation = FVector2D(0.0f, value);
	WidgetCharacterProfile->SetRenderTransform(ProfileTrasform);
}

void ANeoStrifeHUD::Radar()
{
	if (!WidgetCharacterRadarPanel) return;
	if (!APlayer) return;
	if (!GetWorld()) return;

	WidgetCharacterRadarPanel->ClearChildren();

	FVector start = APlayer->GetActorLocation();
	FVector end = start + FVector::UpVector * 200;
	FWidgetTransform blip_trasform;

	LibraryFunction::LibraryMultiSphereTraceByChannel(GetWorld(), start, end, RadarRadius, ECC_Enemy,
		UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetPawn(), false,
		[&](TArray<FHitResult> hit)
		{

			for (int i = 0; i < hit.Num(); i++)
			{
				if (!hit.IsValidIndex(i)) return;

				if (i > WidgetEnemy.Num() - 1)
				{
					WidgetBlip = CreateWidget<UUserWidget>(GetWorld(), WidgetBlipClass);
					WidgetEnemy.Add(WidgetBlip);
				}

				if (WidgetEnemy.IsValidIndex(i) && WidgetEnemy[i] && WidgetCharacterRadarPanel)
				{
					blip_trasform.Translation = CalculateEnemyPosition(hit[i].GetActor());
					blip_trasform.Scale = FVector2D::One();
					WidgetEnemy[i]->SetRenderTransform(blip_trasform);
					if (!WidgetEnemy[i]->IsInViewport()) WidgetCharacterRadarPanel->AddChildToCanvas(WidgetEnemy[i]);
				}
			}
		},
		[this]() { }
	);
}

FVector2D ANeoStrifeHUD::CalculateEnemyPosition(AActor* actor)
{
	FVector location = APlayer->GetActorLocation();//UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetPawn()->GetActorLocation();
	FVector enemy_location = actor->GetActorLocation();
	FVector distance = enemy_location - location;
	FRotator control_rotation = UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetControlRotation();
	control_rotation *= -1;
	control_rotation += FRotator(0, -90, 0);
	FVector result = control_rotation.RotateVector(distance);
	float length = result.Length() / 25.0f;
	length += 19.5f;
	FVector normal = result.GetSafeNormal();
	return FVector2D(normal * length) + FVector2D(76.0f, 107.5f);
}

void ANeoStrifeHUD::HealthDecrease(int total)
{
	TweenProfileDamaged = UDBTweenWidget::DOLocalScaleByCurve("Tween_Profile", .15f, WidgetCharacterProfile, FVector2D(1.1, 1.1), CurveTweenCardAttacking, false);

	switch (total)
	{
		case 0:
			WidgetCharacterBloodSplatter[0]->SetOpacity(1);
			TweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
			TweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindBloodSplatterUpdate);
			TweenHealth_1 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_1", .15f, WidgetCharacterHealths[0], FVector2D(0, 0), CurveTweenHealthHide, false);
			break;
		case 1:
			WidgetCharacterBloodSplatter[0]->SetOpacity(1);
			TweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
			TweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindBloodSplatterUpdate);
			WidgetCharacterBloodSplatter[1]->SetOpacity(1);
			TweenHealth_2 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_2", .15f, WidgetCharacterHealths[1], FVector2D(0, 0), CurveTweenHealthHide, false);
			TweenHealth_3 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_3", .15f, WidgetCharacterHealths[2], FVector2D(0, 0), CurveTweenHealthHide, false);
			break;
		case 2:
			WidgetCharacterBloodSplatter[0]->SetOpacity(1);
			TweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
			TweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindBloodSplatterUpdate);
			TweenHealth_3 = UDBTweenWidget::DOLocalScaleByCurve("Health_Hide_3", .15f, WidgetCharacterHealths[2], FVector2D(0, 0), CurveTweenHealthHide, false);
			break;
		case 3:
			WidgetCharacterBloodSplatter[0]->SetOpacity(1);
			TweenBloodSplatter = UDBTweenFloat::DOFloat("TweenBloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
			TweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindBloodSplatterUpdate);
			break;
		default:
			break;
	}
}

void ANeoStrifeHUD::HealthIncrease(int total)
{
	TweenProfileDamaged = UDBTweenWidget::DOLocalScaleByCurve("Tween_Profile", .15f, WidgetCharacterProfile, FVector2D(1.1, 1.1), CurveTweenCardAttacking, false);

	switch (total)
	{
		case 1:
			TweenHealth_1 = UDBTweenWidget::DOLocalScaleByCurve("Health_Show_1", .15f, WidgetCharacterHealths[0], FVector2D(1.0f, 1.0f), CurveTweenHealthShow, false);
			break;
		case 2:
			WidgetCharacterBloodSplatter[1]->SetOpacity(0);
			TweenHealth_2 = UDBTweenWidget::DOLocalScaleByCurve("Health_Show_2", .15f, WidgetCharacterHealths[1], FVector2D(1.0f, 1.0f), CurveTweenHealthShow, false);
			break;
		case 3:
			TweenHealth_3 = UDBTweenWidget::DOLocalScaleByCurve("Health_Show_3", .15f, WidgetCharacterHealths[2], FVector2D(1.0f, 1.0f), CurveTweenHealthShow, false);
			break;
		default:
			break;
	}
}

void ANeoStrifeHUD::IDisplayingCardHUD(std::vector<FCardComponents> cards)
{
	FSlateBrush brush, brush_line;

	if (cards.empty())
	{
		WidgetCharacterCardsTextDurability->SetText(FText::FromString(""));
		TweenProfileTrasform = UDBTweenFloat::DOFloat("TweenProfileTrasform", .1f, ProfileTrasform.Translation.Y, 250.0f, EaseType::OutBack, false);
		TweenProfileTrasform->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindProfileTrasformUpdate);
		TweenCrosshairLine = UDBTweenWidget::DOLocalScaleByCurve("CrosshairLine", .15f, WidgetCharacterCrosshairLine, FVector2D(0, 0), CurveTweenHealthHide, false);

		for (int i = 0; i < 5; i++)
		{
			WidgetCharacterCardsTexture[i]->SetVisibility(ESlateVisibility::Hidden);
		}
		return;
	}

	if (cards[0].card_type == eCardType::eCardWeaponGun)
		brush_line.SetResourceObject(CrosshairsLine[0]);
	else if (cards[0].card_type == eCardType::eCardWeaponMele)
		brush_line.SetResourceObject(CrosshairsLine[1]);
	else
		brush_line.SetResourceObject(CrosshairsLine[2]);

	WidgetCharacterCrosshairLine->SetBrush(brush_line);

	if (cards.size() <= 2)
	{
		TweenProfileTrasform = UDBTweenFloat::DOFloat("TweenProfileTrasform", .1f, ProfileTrasform.Translation.Y, 50.0f, EaseType::OutBack, false);
		TweenProfileTrasform->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindProfileTrasformUpdate);
	}
	else if (cards.size() <= 4)
	{
		TweenProfileTrasform = UDBTweenFloat::DOFloat("TweenProfileTrasform", .1f, ProfileTrasform.Translation.Y, -45.0f, EaseType::OutBack, false);
		TweenProfileTrasform->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindProfileTrasformUpdate);
	}
	else if (cards.size() == 5)
	{
		TweenProfileTrasform = UDBTweenFloat::DOFloat("TweenProfileTrasform", .1f, ProfileTrasform.Translation.Y, -70.0f, EaseType::OutBack, false);
		TweenProfileTrasform->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindProfileTrasformUpdate);
	}

	for (int i = 0; i < 5; i++)
	{
		if (i > cards.size() - 1)
			WidgetCharacterCardsTexture[i]->SetVisibility(ESlateVisibility::Hidden);
		else
		{
			brush.SetResourceObject(cards[i].card_card);
			WidgetCharacterCardsTexture[i]->SetBrush(brush);
			WidgetCharacterCardsTexture[i]->SetVisibility(ESlateVisibility::Visible);
		}
	}

	WidgetCharacterCardsTextDurability->SetText(FText::AsNumber(cards[0].card_durability));

	TweenCrosshairLine->DBTweenReset("CrosshairLine");
	TweenCardAttacking->DBTweenReset("CardAttacking");
	TweenCardTextAttacking->DBTweenReset("CardTextAttacking");

	if (WidgetCharacterCrosshairLine->RenderTransform.Scale == FVector2D::Zero())
		TweenCrosshairLine = UDBTweenWidget::DOLocalScaleByCurve("CrosshairLine", .15f, WidgetCharacterCrosshairLine, FVector2D(.7f, .7f), CurveTweenHealthShow, false);
	else
		TweenCrosshairLine = UDBTweenWidget::DOLocalScaleByCurve("CrosshairLine", .15f, WidgetCharacterCrosshairLine, FVector2D(1, 1), CurveTweenCardAttacking, false);

	TweenCardAttacking = UDBTweenWidget::DOLocalScaleByCurve("CardAttacking", .15f, WidgetCharacterCardsTexture[0], FVector2D(1.1f, 1.1f), CurveTweenCardAttacking, false);
	TweenCardTextAttacking = UDBTweenWidget::DOLocalScaleByCurve("CardTextAttacking", .2f, WidgetCharacterCardsTextDurability, FVector2D(1.1f, 1.1f), CurveTweenCardAttacking, false);
}

void ANeoStrifeHUD::IDisplayingHealthHUD(int total_health, int type)
{
	switch (type)
	{
		case 0:
			HealthIncrease(total_health);
			break;
		case 1:
			HealthDecrease(total_health);
			break;
		default:
			break;
	}
}

void ANeoStrifeHUD::IDisplayingStaminaHUD(float value)
{
	WidgetCharacterStamina->SetPercent(value);

	if (value >= .99f && WidgetCharacterStamina->RenderTransform.Scale != FVector2D::Zero())
	{
		TweenStamina = UDBTweenWidget::DOLocalScaleByCurve("Stamina", .15f, WidgetCharacterStamina, FVector2D(0, 0), CurveTweenHealthHide, false);
		return;
	}

	if (value < .99f && WidgetCharacterStamina->RenderTransform.Scale == FVector2D::Zero())
	{
		TweenStamina = UDBTweenWidget::DOLocalScaleByCurve("Stamina", .15f, WidgetCharacterStamina, FVector2D(1, 1), CurveTweenHealthShow, false);
		return;
	}

	TweenStamina = UDBTweenWidget::DOLocalScaleByCurve("Stamina", .15f, WidgetCharacterStamina, FVector2D(1.1, 1.1), CurveTweenCardAttacking, false);
}

void ANeoStrifeHUD::IDisplayDisableCardHUD(bool value)
{
	FVector2D scale = value ? FVector2D(1, 1) : FVector2D(0, 0);
	UCurveFloat* line = value ? CurveTweenHealthShow : CurveTweenHealthHide;
	TweenCardDisable = UDBTweenWidget::DOLocalScaleByCurve("CardAttacking", .15f, WidgetCharacterDisable, scale, line, false);
}

void ANeoStrifeHUD::IChangeCrosshairHUD(int crosshair_type)
{
	FSlateBrush brush;
	brush.SetResourceObject(Crosshairs[crosshair_type]);
	WidgetCharacterCrosshair->SetBrush(brush);
}

void ANeoStrifeHUD::IChangeMovementDisplayHUD(int movement_type)
{
	FSlateBrush brush;
	brush.SetResourceObject(Movements[movement_type]);
	WidgetCharacterMovementDisplay->SetBrush(brush);
}

void ANeoStrifeHUD::IFloatingPanelHUD(float yPos, float angle, FVector2D scale)
{
	FVector2D Translation(0.0f, yPos);
	FVector2D Shear(0.0f, 0.0f);
	float Angle = 0.0f;

	FWidgetTransform NewTransform;
	NewTransform.Translation = Translation;
	NewTransform.Scale = scale;
	NewTransform.Shear = Shear;
	NewTransform.Angle = angle;

	WidgetCharacterFloatingPanel->SetRenderTransform(NewTransform);
}
