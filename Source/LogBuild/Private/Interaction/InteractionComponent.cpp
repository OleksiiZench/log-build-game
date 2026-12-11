// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Interaction/InteractionComponent.h"

#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

#include "Interaction/Interactable.h"
#include "LogBuild.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	InteractDistance = 250.0f;
	bDrawDebug = true;
}

void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	AActor *NewFocus = FindInteractable();
	
	if (NewFocus != FocusedActor.Get())
	{
		FocusedActor = NewFocus;
		UE_LOG(LogLogBuild, Log, TEXT("Focus: %s"), *GetNameSafe(NewFocus));
	}
}

void UInteractionComponent::TryInteract()
{
	if (AActor *TargetActor = FocusedActor.Get())
		IInteractable::Execute_Interact(TargetActor, Cast<APawn>(GetOwner()));
}

AActor* UInteractionComponent::FindInteractable() const
{
	const APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn || !Pawn->IsLocallyControlled())
		return nullptr;
	
	const APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
	if (!PC)
		return nullptr;
	
	FVector Start;
	FRotator Rotation;
	PC->GetPlayerViewPoint(Start, Rotation);
	const FVector End = Start + Rotation.Vector() * InteractDistance;
	
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(Pawn);
	
	FHitResult HitResult;
	GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, CollisionParams);
	
	if (bDrawDebug && HitResult.bBlockingHit)
		DrawDebugPoint(GetWorld(), HitResult.ImpactPoint, 8.0f, FColor::Green);
	
	AActor *HitActor = HitResult.GetActor();
	
	if (!HitActor || !HitActor->Implements<UInteractable>())
		return nullptr;
	
	return HitActor;
}

