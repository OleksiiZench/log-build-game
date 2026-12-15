// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Carry/LogPile.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

#include "Carry/CarryComponent.h"

ALogPile::ALogPile()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = MeshComponent;
}

void ALogPile::Interact_Implementation(APawn* InstigatorPawn)
{
	if (!InstigatorPawn)
		return;
	
	if (UCarryComponent *Carry = InstigatorPawn->FindComponentByClass<UCarryComponent>())
		Carry->AddLog();
}
