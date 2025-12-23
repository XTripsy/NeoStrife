// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "Interface/InterfaceGameMode.h"

AProjectile::AProjectile(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> niagara_trail(TEXT("/Game/Niagara/NS_Trail"));
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> niagara_impact(TEXT("/Game/Niagara/NS_Impact"));

	NiagaraTrailComponent = ObjectInitializer.CreateDefaultSubobject<UNiagaraComponent>(this, TEXT("NiagaraTrail"));
	NiagaraImpactComponent = ObjectInitializer.CreateDefaultSubobject<UNiagaraComponent>(this, TEXT("NiagaraImpact"));
	NiagaraTrailComponent->SetupAttachment(RootComponent);
	NiagaraImpactComponent->SetupAttachment(RootComponent);

	NiagaraTrailComponent->SetAsset(niagara_trail.Object);
	NiagaraImpactComponent->SetAsset(niagara_impact.Object);

	NiagaraTrailComponent->bAutoActivate = false;
	NiagaraImpactComponent->bAutoActivate = false;

	RootComponent->SetMobility(EComponentMobility::Movable);
	this->SetActorHiddenInGame(true);
}

AProjectile::~AProjectile()
{

}

void AProjectile::BeginPlay()
{
	InterfaceGameMode = Cast<IInterfaceGameMode>(GetWorld()->GetAuthGameMode());
}

void AProjectile::End()
{
	//this->SetActorHiddenInGame(true);
	NiagaraTrailComponent->SetActive(false);
	NiagaraImpactComponent->SetActive(bIsHit);
	InterfaceGameMode->IAddProjectile(this);
}

void AProjectile::IActivate(FVector start_location, FVector hit_location, FVector hit_normal, bool bIsHited,
	UNiagaraSystem* niagara_trail, UNiagaraSystem* niagara_impact)
{
	NiagaraTrailComponent->SetAsset(niagara_trail);
	NiagaraImpactComponent->SetAsset(niagara_impact);

	float distance = FVector::Dist(start_location, hit_location);
	float normal = FMath::Clamp(distance / 10000, .25f, 1.0f);
	bIsHit = bIsHited;
	this->SetActorHiddenInGame(false);
	this->SetActorLocation(start_location);
	this->SetActorRotation(FRotationMatrix::MakeFromX(hit_normal).Rotator());
	TweenActor = UDBTweenActor::DOMove("Move", normal, this, hit_location, EaseType::Linear, false);
	TweenActor->OnComplete.AddUniqueDynamic(this, &AProjectile::End);
	NiagaraTrailComponent->SetActive(true);
}

