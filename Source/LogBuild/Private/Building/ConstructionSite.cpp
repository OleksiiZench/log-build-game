// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Building/ConstructionSite.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

AConstructionSite::AConstructionSite()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(FName("Mesh"));
	MeshComponent->SetCollisionProfileName(FName("BlockAll"));
	RootComponent = MeshComponent;
}

void AConstructionSite::Init(UStaticMesh* InMesh)
{
	MeshComponent->SetStaticMesh(InMesh);
}
