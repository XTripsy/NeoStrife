// Fill out your copyright notice in the Description page of Project Settings.


#include "../ComponentsHUD/MyCrosshairComponentHUD.h"
#include "../ComponentsHUD/MyCardComponentHUD.h"
#include <Engine/Engine.h>
#include <Blueprint/WidgetTree.h>
#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Widgets/Layout/SConstraintCanvas.h>
#include <Components/Widget.h>
#include <Components/Image.h>

// Sets default values for this component's properties
UMyCrosshairComponentHUD::UMyCrosshairComponentHUD()
{
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_default_crosshair(TEXT("/Game/Widget/Texture/DefaultCrosshair"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_hook_crosshair(TEXT("/Game/Widget/Texture/HookCrosshair"));
	_crosshairs.Add(texture_default_crosshair.Object);
	_crosshairs.Add(texture_hook_crosshair.Object);

	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_rifle_crosshair(TEXT("/Game/Widget/Texture/RifleCrosshairLine"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_sword_crosshair(TEXT("/Game/Widget/Texture/SwordCrosshairLine"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_ability_crosshair(TEXT("/Game/Widget/Texture/AbilityCrosshairLine"));
	static ConstructorHelpers::FObjectFinder<UTexture2D> texture_deflect_crosshair(TEXT("/Game/Widget/Texture/DeflectCrosshair"));
	_crosshairsLine.Add(texture_rifle_crosshair.Object);
	_crosshairsLine.Add(texture_sword_crosshair.Object);
	_crosshairsLine.Add(texture_ability_crosshair.Object);
	_crosshairsLine.Add(texture_deflect_crosshair.Object);
}

void UMyCrosshairComponentHUD::Init(UCanvasPanel* widget)
{
	UClass* crosshairClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Crosshair.WCBP_Crosshair_C")));
	UUserWidget* crosshairHUD = CreateWidget<UUserWidget>(GetWorld(), crosshairClass);
	UCanvasPanelSlot* slot = widget->AddChildToCanvas(crosshairHUD);
	slot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
	slot->SetAlignment(FVector2D(0.5f, 0.0f));
	slot->SetPosition(FVector2D(0.0f, 0.0f));
	slot->SetSize(FVector2D(0.0f, 0.0f));

	_widgetCrosshair = Cast<UImage>(crosshairHUD->WidgetTree->FindWidget(FName("Crosshair")));
	_widgetCrosshairLine = Cast<UImage>(crosshairHUD->WidgetTree->FindWidget(FName("CrosshairLine")));

	UMyCardComponentHUD* cardComp = GetOwner()->FindComponentByClass<UMyCardComponentHUD>();
	if (cardComp) 
		cardComp->OnCrosshairChanged.BindUObject(this, &UMyCrosshairComponentHUD::_ChangeCrosshairCard);
}

void UMyCrosshairComponentHUD::ChangeCrosshair(int type)
{
	FSlateBrush brush;
	brush.SetResourceObject(_crosshairs[type]);
	_widgetCrosshair->SetBrush(brush);
}

void UMyCrosshairComponentHUD::_ChangeCrosshairCard(int type)
{
	if (type == -1) return;

	UE_LOG(LogTemp, Display, TEXT("id %d"), type);

	FSlateBrush brush;
	brush.SetResourceObject(_crosshairsLine[type]);
	_widgetCrosshairLine->SetBrush(brush);
}
