// Fill out your copyright notice in the Description page of Project Settings.


#include "Card.h"
#include "Components/BillboardComponent.h"
#include "Components/SphereComponent.h"

ACard::ACard()
{
	Tags.Add(FName("ActiveCard"));

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot")); 
	RootComponent = DefaultSceneRoot;

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SphereCollision->InitSphereRadius(50.0f);
	SphereCollision->SetCollisionProfileName(TEXT("Card"));
	SphereCollision->SetupAttachment(RootComponent);
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereCollision->SetGenerateOverlapEvents(true);
	SphereCollision->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	SphereCollision->OnComponentBeginOverlap.AddUniqueDynamic(this, &ACard::OnOverlapBegin);

	CardBillboard = CreateDefaultSubobject<UBillboardComponent>(TEXT("CardBillboard"));
	CardBillboard->SetupAttachment(RootComponent);
	CardBillboard->SetHiddenInGame(false);

	RootComponent->SetMobility(EComponentMobility::Movable);
}

ACard::~ACard()
{

}

void ACard::BeginPlay()
{
	Super::BeginPlay();
	CardBillboard->SetSprite(Card->CardComponents.card_card);
}

void ACard::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->ActorHasTag("Character"))
	{
		SphereCollision->OnComponentBeginOverlap.RemoveDynamic(this, &ACard::OnOverlapBegin);
		SetActorHiddenInGame(true);
		Tags.Add(FName("DeactiveCard"));

		if (IInterfaceCharacter* interface_character = Cast<IInterfaceCharacter>(OtherActor))
			interface_character->IAddCard(Card->CardComponents);
	}
}
