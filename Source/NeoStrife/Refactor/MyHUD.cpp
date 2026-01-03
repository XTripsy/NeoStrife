// Fill out your copyright notice in the Description page of Project Settings.


#include "../Refactor/MyHUD.h"
#include "../ComponentsHUD/MyStaminaComponentHUD.h"
#include "../ComponentsHUD/MyMovementComponentHUD.h"
#include "../ComponentsHUD/MyHealthComponentHUD.h"
#include "../ComponentsHUD/MyCardComponentHUD.h"
#include "../ComponentsHUD/MyCrosshairComponentHUD.h"
#include "../ComponentsHUD/MyProfileComponentHUD.h"
#include <Blueprint/WidgetTree.h>
#include <Blueprint/UserWidget.h>
#include <Components/Widget.h>
#include <Components/CanvasPanel.h>
#include <Kismet/GameplayStatics.h>
#include <Rendering/SlateRenderTransform.h>

AMyHUD::AMyHUD()
{
	profileComponent = CreateDefaultSubobject<UMyProfileComponentHUD>(TEXT("ProfileComponent"));
	staminaComponent = CreateDefaultSubobject<UMyStaminaComponentHUD>(TEXT("StaminaComponent"));
	movementComponent = CreateDefaultSubobject<UMyMovementComponentHUD>(TEXT("MovementComponent"));
	healthComponent = CreateDefaultSubobject<UMyHealthComponentHUD>(TEXT("HealthComponent"));
	cardComponent = CreateDefaultSubobject<UMyCardComponentHUD>(TEXT("CardComponent"));
	crosshairComponent = CreateDefaultSubobject<UMyCrosshairComponentHUD>(TEXT("CrosshairComponent"));
}

void AMyHUD::BeginPlay()
{
	Super::BeginPlay();

	UClass* WidgetClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/WBP_Character.WBP_Character_C")));
	_widgetCharacter = CreateWidget<UUserWidget>(GetWorld(), WidgetClass);

	if (!_widgetCharacter) return;

	_widgetCharacter->AddToViewport();

	UCanvasPanel* mainPanel = Cast<UCanvasPanel>(_widgetCharacter->WidgetTree->FindWidget(FName("CanvasPanel")));
	UCanvasPanel* floatingPanel = Cast<UCanvasPanel>(_widgetCharacter->WidgetTree->FindWidget(FName("FloatingPanel")));
	_widgetFloating = Cast<UWidget>(floatingPanel);
	profileComponent->Init(floatingPanel);
	staminaComponent->Init(mainPanel);
	movementComponent->Init(floatingPanel);
	healthComponent->Init(floatingPanel, mainPanel);
	cardComponent->Init(floatingPanel);
	crosshairComponent->Init(mainPanel);
}

void AMyHUD::IFloatingPanelHUD(float yPos, float angle, FVector2D scale)
{
	FVector2D Translation(0.0f, yPos);
	FVector2D Shear(0.0f, 0.0f);
	float Angle = 0.0f;

	FWidgetTransform NewTransform;
	NewTransform.Translation = Translation;
	NewTransform.Scale = scale;
	NewTransform.Shear = Shear;
	NewTransform.Angle = angle;

	if (!_widgetFloating) return;

	_widgetFloating->SetRenderTransform(NewTransform);
}

void AMyHUD::IDisplayingCardHUD(TArray<FCardComponents> cards, int condition)
{
	cardComponent->DisplayingCard(cards, condition);
}

void AMyHUD::IDisplayingHealthHUD(int total_health, int type)
{
	switch (type)
	{
	case 0:
		healthComponent->HealthIncrease(total_health);
		break;
	case 1:
		healthComponent->HealthDecrease(total_health);
		break;
	default:
		break;
	}
}

void AMyHUD::IDisplayingStaminaHUD(float value)
{
	if (!staminaComponent) return;

	staminaComponent->DisplayingStamina(value);
}

void AMyHUD::IChangeMovementDisplayHUD(int movement_type)
{
	if (!movementComponent) return;

	movementComponent->DisplayingMovement(movement_type);
}

void AMyHUD::IChangeCrosshairHUD(int index)
{
	crosshairComponent->ChangeCrosshair(index);
}
