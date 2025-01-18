// Fill out your copyright notice in the Description page of Project Settings.


#include "NeoStrifeHUD.h"
#include "Blueprint/WidgetTree.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"

ANeoStrifeHUD::ANeoStrifeHUD()
{
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureDefaultCrosshair(TEXT("/Game/Widget/Texture/DefaultCrosshair"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureHookCrosshair(TEXT("/Game/Widget/Texture/HookCrosshair"));
	Crosshairs.Add(TextureDefaultCrosshair.Object);
	Crosshairs.Add(TextureHookCrosshair.Object);

	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementIdle(TEXT("/Game/Widget/Texture/Idle"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementRun(TEXT("/Game/Widget/Texture/Run"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementFalling(TEXT("/Game/Widget/Texture/Falling"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementJump(TEXT("/Game/Widget/Texture/Jump"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementWallRun(TEXT("/Game/Widget/Texture/WallRun"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementSlide(TEXT("/Game/Widget/Texture/Slide"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementHook(TEXT("/Game/Widget/Texture/Hook"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementVault(TEXT("/Game/Widget/Texture/Vault"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementZipline(TEXT("/Game/Widget/Texture/Zipline"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> TextureMovementDash(TEXT("/Game/Widget/Texture/Dash"));
	Movements.Add(TextureMovementIdle.Object);
	Movements.Add(TextureMovementRun.Object);
	Movements.Add(TextureMovementFalling.Object);
	Movements.Add(TextureMovementJump.Object);
	Movements.Add(TextureMovementWallRun.Object);
	Movements.Add(TextureMovementSlide.Object);
	Movements.Add(TextureMovementHook.Object);
	Movements.Add(TextureMovementVault.Object);
	Movements.Add(TextureMovementZipline.Object);
	Movements.Add(TextureMovementDash.Object);
}

void ANeoStrifeHUD::BeginPlay()
{
	Super::BeginPlay();

	WidgetClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/WBP_Character.WBP_Character_C")));
	WidgetCharacter = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);
	WidgetCharacter->AddToViewport();

	/*WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("FirstCard"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[0]));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_1"))));
	WidgetCharacterCardsTextName.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardName_1"))));
	WidgetCharacterCardsTextDurability.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardDurability_1"))));

	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("SecondCard"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[1]));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_2"))));
	WidgetCharacterCardsTextName.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardName_2"))));
	WidgetCharacterCardsTextDurability.Add(Cast<UTextBlock>(WidgetCharacter->WidgetTree->FindWidget(FName("CardDurability_2"))));*/

	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("Card_1"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[0]));
	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("Card_2"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[1]));
	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("Card_3"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[2]));
	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("Card_4"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[3]));
	WidgetCharacterCards.Add(Cast<UOverlay>(WidgetCharacter->WidgetTree->FindWidget(FName("Card_5"))));
	OverlayWidget.Add(StaticCast<UWidget*>(WidgetCharacterCards[4]));

	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_1"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_2"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_3"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_4"))));
	WidgetCharacterCardsTexture.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("CardTexture_5"))));

	WidgetCharacterHealths.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Heart_3"))));
	WidgetCharacterHealths.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Heart_2"))));
	WidgetCharacterHealths.Add(Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Heart_1"))));

	WidgetCharacterBloodSplatter = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("BloodSplatter")));
	WidgetCharacterBloodSplatter->SetOpacity(0);

	WidgetCharacterCrosshair = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("Crosshair")));
	WidgetCharacterMovementDisplay = Cast<UImage>(WidgetCharacter->WidgetTree->FindWidget(FName("MovementDisplay")));
	WidgetCharacterFloatingPanel = Cast<UWidget>(WidgetCharacter->WidgetTree->FindWidget(FName("FloatingPanel")));

	OverlayWidget[0]->SetVisibility(ESlateVisibility::Hidden);
	OverlayWidget[1]->SetVisibility(ESlateVisibility::Hidden);
}

void ANeoStrifeHUD::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	/*float time = GetWorld()->GetTimeSeconds();
	UE_LOG(LogTemp, Error, TEXT("time %f"), time);*/
}

void ANeoStrifeHUD::BindBloodSplatterUpdate(float value)
{
	WidgetCharacterBloodSplatter->SetOpacity(value);
}

void ANeoStrifeHUD::IDisplayingCardHUD(std::vector<FCardComponents> cards)
{
	FSlateBrush brush;

	if (cards.empty())
	{
		for (size_t i = 0; i < 5; i++)
		{
			OverlayWidget[i]->SetVisibility(ESlateVisibility::Hidden);
		}
		return;
	}

	for (size_t i = 0; i < 5; i++)
	{
		if (i > cards.size()-1)
			OverlayWidget[i]->SetVisibility(ESlateVisibility::Hidden);
		else
		{
			brush.SetResourceObject(cards[i].card_card);
			WidgetCharacterCardsTexture[i]->SetBrush(brush);
			OverlayWidget[i]->SetVisibility(ESlateVisibility::Visible);
		}
	}
}

void ANeoStrifeHUD::IDisplayingHealthHUD(int total_health)
{
	for (int i = 0; i < WidgetCharacterHealths.Num(); i++)
	{
		if (i == total_health)
		{
			WidgetCharacterBloodSplatter->SetOpacity(1);
			WidgetCharacterHealths[i]->SetVisibility(ESlateVisibility::Hidden);
			TweenBloodSplatter = UDBTweenFloat::DOFloat("BloodSplatter", 1.0f, 1, 0, EaseType::InOutBounce, false);
			TweenBloodSplatter->OnUpdate.AddUniqueDynamic(this, &ANeoStrifeHUD::BindBloodSplatterUpdate);
			return;
		}

		WidgetCharacterHealths[i]->SetVisibility(ESlateVisibility::Visible);
		
	}
}

void ANeoStrifeHUD::IChangeCrosshair(int crosshair_type)
{
	FSlateBrush brush;
	brush.SetResourceObject(Crosshairs[crosshair_type]);
	WidgetCharacterCrosshair->SetBrush(brush);
}

void ANeoStrifeHUD::IChangeMovementDisplay(int movement_type)
{
	FSlateBrush brush;
	brush.SetResourceObject(Movements[movement_type]);
	WidgetCharacterMovementDisplay->SetBrush(brush);
}

void ANeoStrifeHUD::IFloatingPanel(float yPos, float angle, FVector2D scale)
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
