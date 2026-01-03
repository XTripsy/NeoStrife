// Fill out your copyright notice in the Description page of Project Settings.


#include "../ComponentsHUD/MyMovementComponentHUD.h"
#include <Engine/Engine.h>
#include <Blueprint/WidgetTree.h>
#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Widgets/Layout/SConstraintCanvas.h>
#include <Components/Widget.h>
#include <Components/Image.h>

// Sets default values for this component's properties
UMyMovementComponentHUD::UMyMovementComponentHUD()
{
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
	_movements.Add(texture_movement_idle.Object);
	_movements.Add(texture_movement_run.Object);
	_movements.Add(texture_movement_falling.Object);
	_movements.Add(texture_movement_jump.Object);
	_movements.Add(texture_movement_wallRun.Object);
	_movements.Add(texture_movement_slide.Object);
	_movements.Add(texture_movement_hook.Object);
	_movements.Add(texture_movement_vault.Object);
	_movements.Add(texture_movement_zipline.Object);
	_movements.Add(texture_movement_dash.Object);
}

void UMyMovementComponentHUD::Init(UCanvasPanel* widget)
{
	UClass* movementClass = LoadClass<UUserWidget>(nullptr, (TEXT("/Game/Widget/Components/WCBP_Movement.WCBP_Movement_C")));
	UUserWidget* movementHUD = CreateWidget<UUserWidget>(GetWorld(), movementClass);
	UCanvasPanelSlot* slot = widget->AddChildToCanvas(movementHUD);
	slot->SetAnchors(FAnchors(1.0f, 1.0f, 1.0f, 1.0f));
	slot->SetAlignment(FVector2D(0.0f, 0.0f));
	slot->SetPosition(FVector2D(-530.0f, -100.0f));
	slot->SetSize(FVector2D(300.0f, 100.0f));

	_widgetCharacterMovementDisplay = Cast<UImage>(movementHUD->WidgetTree->FindWidget(FName("MovementDisplay")));
}

void UMyMovementComponentHUD::DisplayingMovement(int index)
{
	if (!_movements.IsValidIndex(index) || !_widgetCharacterMovementDisplay) return;

	FSlateBrush brush;
	brush.SetResourceObject(_movements[index]);
	_widgetCharacterMovementDisplay->SetBrush(brush);
}

