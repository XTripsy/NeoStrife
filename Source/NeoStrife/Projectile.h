// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "DBTweenFloat.h"
#include "DBTweenActor.h"
#include "GameFramework/GameModeBase.h"
#include "Interface/InterfaceProjectile.h"
#include "NiagaraSystem.h"
#include "Projectile.generated.h"

class IInterfaceGameMode;

UCLASS()
class NEOSTRIFE_API AProjectile : public AActor, public IInterfaceProjectile
{
	GENERATED_BODY()

	UNiagaraComponent* NiagaraTrailComponent;
	UNiagaraComponent* NiagaraImpactComponent;
	
public:	
	AProjectile(const FObjectInitializer& ObjectInitializer);
	virtual ~AProjectile() noexcept override;

protected:
	virtual void BeginPlay() override;

private:
	IInterfaceGameMode* InterfaceGameMode;
	UDBTweenActor* TweenActor;
	bool bIsHit;

private:
	UFUNCTION()
	void End();

public:
	virtual void IActivate(FVector start_location, FVector hit_location, FVector hit_normal, bool bIsHited,
		UNiagaraSystem* niagara_trail, UNiagaraSystem* niagara_impact) override;
};
