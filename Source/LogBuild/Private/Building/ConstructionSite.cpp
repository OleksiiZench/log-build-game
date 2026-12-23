// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Building/ConstructionSite.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/Pawn.h"

#include "Building/WallDefinition.h"
#include "LogBuild.h"
#include "Carry/CarryComponent.h"
#include "Building/ConstructionSubsystem.h"
#include "LogBuild.h"

AConstructionSite::AConstructionSite()
{
	PrimaryActorTick.bCanEverTick = false;
	
	NextSlot = 0;
	
	GhostMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(FName("GhostMesh"));
	RootComponent = GhostMeshComponent;
	GhostMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GhostMeshComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	GhostMeshComponent->SetCollisionResponseToChannel(ECC_Building, ECR_Block);
	GhostMeshComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GhostMeshComponent->SetCastShadow(false);
}

void AConstructionSite::BeginPlay()
{
	Super::BeginPlay();
	
	if (UConstructionSubsystem *Subsystem = GetWorld()->GetSubsystem<UConstructionSubsystem>())
		Subsystem->RegisterSite(this);
}

void AConstructionSite::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld *World = GetWorld())
	{
		if (UConstructionSubsystem *Subsystem = World->GetSubsystem<UConstructionSubsystem>())
			Subsystem->UnregisterSite(this);
	}
	
	Super::EndPlay(EndPlayReason);
}

void AConstructionSite::Interact_Implementation(APawn* InstigatorPawn)
{
	if (!Definition || !Definition->Slots.IsValidIndex(NextSlot))
		return;

	const FWallSlot &Slot = Definition->Slots[NextSlot];
	if (!Slot.Mesh)
	{
		UE_LOG(LogLogBuild, Warning, TEXT("%s: slot %d has no mesh"), *GetNameSafe(Definition), NextSlot);
		return;
	}

	UCarryComponent *Carry = InstigatorPawn ? InstigatorPawn->FindComponentByClass<UCarryComponent>() : nullptr;
	if (!Carry || !Carry->RemoveLog())
		return;

	++NextSlot;
	
	if (Slot.Mesh)
	{
		UStaticMeshComponent* Log = NewObject<UStaticMeshComponent>(this);
		Log->SetStaticMesh(Slot.Mesh);
		Log->SetCollisionProfileName(FName("BlockAll"));
		Log->SetCollisionResponseToChannel(ECC_Building, ECR_Block);
		Log->RegisterComponent();
		Log->AttachToComponent(GhostMeshComponent, FAttachmentTransformRules::KeepRelativeTransform);
		Log->SetRelativeTransform(Slot.Transform);
		PlacedLogs.Add(Log);
	}
	
	if (!Definition->Slots.IsValidIndex(NextSlot))
	{
		GhostMeshComponent->SetVisibility(false,false);
		GhostMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AConstructionSite::Init(UWallDefinition* InDefinition, UMaterialInterface* GhostMaterial)
{
	if (!InDefinition)
		return;
	
	Definition = InDefinition;
	ConnectorsOccupied.Init(false, Definition->Connectors.Num());
	GhostMeshComponent->SetStaticMesh(Definition->PreviewMesh);
	
	if (GhostMaterial)
	{
		for (int32 i = 0; i < GhostMeshComponent->GetNumMaterials(); ++i)
		{
			GhostMeshComponent->SetMaterial(i, GhostMaterial);
		}
	}
}

int32 AConstructionSite::GetConnectorCount() const
{
	return Definition ? Definition->Connectors.Num() : 0;
}

bool AConstructionSite::IsConnectorFree(int32 Index) const
{
	return ConnectorsOccupied.IsValidIndex(Index) && !ConnectorsOccupied[Index];
}

void AConstructionSite::SetConnectorOccupied(int32 Index)
{
	if (ConnectorsOccupied.IsValidIndex(Index))
		ConnectorsOccupied[Index] = true;
}

FTransform AConstructionSite::GetConnectorWorldTransform(int32 Index) const
{
	if (!Definition || !Definition->Connectors.IsValidIndex(Index))
		return GetActorTransform();
	
	return Definition->Connectors[Index] * GetActorTransform();
}
