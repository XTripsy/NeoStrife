// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <functional>

/**
 * 
 */
class NEOSTRIFE_API LibraryFunction
{
public:
	void LibraryCapsuleTraceByChannel(UWorld* World, FVector Start, FVector End, float Radius, float HalfHeight,
		ECollisionChannel TraceChannel, const AActor* ignore, bool isDebug, std::function<void(FHitResult)> onHit, std::function<void()> unHit);
	void LibrarySphereTraceByChannel(UWorld* World, FVector Start, FVector End, float Radius,
		ECollisionChannel TraceChannel, const AActor* ignore, bool isDebug, std::function<void(FHitResult)> onHit, std::function<void()> unHit);
	void LibraryLineTraceByChannel(UWorld* World, FVector Start, FVector End,
		ECollisionChannel TraceChannel, const AActor* ignore, bool isDebug, std::function<void(FHitResult)> onHit, std::function<void()> unHit);
	void LibraryBoxTraceByChannel(UWorld* World, FVector Start, FVector End, FVector BoxExtent,
		ECollisionChannel TraceChannel, const AActor* ignore, bool isDebug, std::function<void(FHitResult)> onHit, std::function<void()> unHit);
};
