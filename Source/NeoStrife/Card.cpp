// Fill out your copyright notice in the Description page of Project Settings.


#include "Card.h"
#include "Components/SphereComponent.h"

ACard::ACard()
{
	Tags.Add(FName("ActiveCard"));

	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot")); 
	RootComponent = DefaultSceneRoot;

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SphereCollision->InitSphereRadius(50.0f);
	SphereCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SphereCollision->SetupAttachment(RootComponent);
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereCollision->SetGenerateOverlapEvents(true);
	SphereCollision->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	SphereCollision->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	SphereCollision->OnComponentBeginOverlap.AddUniqueDynamic(this, &ACard::OnOverlapBegin);

	CardMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CardMesh")); 
	CardMesh->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Card/SM_Card"));
	CardMesh->SetStaticMesh(MeshAsset.Object);
	CardMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	RootComponent->SetMobility(EComponentMobility::Movable);
}

ACard::~ACard()
{

}

void ACard::BeginPlay()
{
	Super::BeginPlay();
	UMaterialInterface* Material = CardMesh->GetMaterial(0);
	DynamicMaterialInstance = UMaterialInstanceDynamic::Create(Material, this);
	CardMesh->SetMaterial(0, DynamicMaterialInstance);
	DynamicMaterialInstance->SetTextureParameterValue(TEXT("CardTexture"), Card->CardComponents.card_card);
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
