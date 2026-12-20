// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Carry/DroppedLog.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "GameFramework/Pawn.h"

#include "Carry/CarryComponent.h"

ADroppedLog::ADroppedLog()
{
	PrimaryActorTick.bCanEverTick = false;

	MassKg = 20.0f;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	MeshComponent->SetSimulatePhysics(true);
}

void ADroppedLog::BeginPlay()
{
	Super::BeginPlay();
	
	MeshComponent->SetMassOverrideInKg(NAME_None, MassKg, true);
}

void ADroppedLog::Interact_Implementation(APawn* InstigatorPawn)
{
	if (!InstigatorPawn)
		return;
	
	UCarryComponent *Carry = InstigatorPawn->FindComponentByClass<UCarryComponent>();
	if (Carry && Carry->AddLog())
		Destroy();
}

void ADroppedLog::Throw(const FVector& Velocity)
{
	MeshComponent->AddImpulse(Velocity, NAME_None, true);
}
