// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Interaction/InteractionComponent.h"

#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

#include "Interaction/Interactable.h"

UInteractionComponent::UInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	InteractDistance = 250.0f;
}

void UInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	FocusedActor = FindInteractable();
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
	
	AActor *HitActor = HitResult.GetActor();
	
	if (!HitActor || !HitActor->Implements<UInteractable>())
		return nullptr;
	
	return HitActor;
}

