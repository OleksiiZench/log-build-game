// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Building/BuildingComponent.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInterface.h"

#include "Building/ConstructionSite.h"
#include "Building/WallDefinition.h"

UBuildingComponent::UBuildingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	PlacementDistance = 400.0f;
	MaxSlopeAngle = 25.0f;
	bCanPlace = false;
}

void UBuildingComponent::BeginPlay()
{
	Super::BeginPlay();

	InitPreviewMesh();
}

void UBuildingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (PreviewMesh && PreviewMesh->GetStaticMesh())
		UpdatePreview();
}

void UBuildingComponent::SelectWall(int32 Index)
{
	CurrentWall = Walls.IsValidIndex(Index) ? Walls[Index].Get() : nullptr;
	
	PreviewMesh->SetStaticMesh(CurrentWall ? CurrentWall->PreviewMesh.Get() : nullptr);
	PreviewMesh->SetVisibility(false);
	bCanPlace = false;
}

void UBuildingComponent::PlaceWall()
{
	if (!bCanPlace || !CurrentWall)
		return;
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	AConstructionSite *Site = GetWorld()->SpawnActor<AConstructionSite>(AConstructionSite::StaticClass(), PreviewMesh->GetComponentTransform(), SpawnParams);
	if (Site != nullptr)
		Site->Init(CurrentWall, GhostMaterial);
}

void UBuildingComponent::UpdatePreview()
{
	const APawn *Pawn = Cast<APawn>(GetOwner());
	const APlayerController *PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (!PC || !PC->IsLocalController())
		return;
	
	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector End = ViewLocation + ViewRotation.Vector() * PlacementDistance;
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Pawn);
	
	FHitResult HitResult;
	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, ViewLocation, End, ECollisionChannel::ECC_Visibility, QueryParams);
	if (!bHit)
		bHit = GetWorld()->LineTraceSingleByChannel(HitResult, End, End - FVector(0.0f, 0.0f, 1000.0f), ECollisionChannel::ECC_Visibility, QueryParams);
	
	PreviewMesh->SetVisibility(bHit);
	if (!bHit)
	{
		bCanPlace = false;
		return;
	}
	
	const FRotator Rotation(0.0f, ViewRotation.Yaw + MeshYawOffset, 0.0f);
	
	FVector Location = HitResult.ImpactPoint;
	Location.Z -= PreviewMesh->GetStaticMesh()->GetBoundingBox().Min.Z;
	
	const FTransform Transform(Rotation, Location);
	PreviewMesh->SetWorldTransform(Transform);
	
	bCanPlace = IsPlacementValid(Transform, HitResult.ImpactNormal);
	
	UMaterialInterface* Material = bCanPlace ? ValidMaterial : InvalidMaterial;
	for (int32 i = 0; i < PreviewMesh->GetNumMaterials(); ++i)
		PreviewMesh->SetMaterial(i, Material);
}

bool UBuildingComponent::IsPlacementValid(const FTransform& Transform, const FVector& GroundNormal) const
{
	if (GroundNormal.Z < FMath::Cos(FMath::DegreesToRadians(MaxSlopeAngle)))
		return false;
	
	const FBox Box = PreviewMesh->GetStaticMesh()->GetBoundingBox();
	
	constexpr float GroundGap = 10.0f;
	FVector Center = Transform.TransformPosition(Box.GetCenter());
	Center.Z += GroundGap;
	const FVector Extent = Box.GetExtent() - FVector(2.0f, 2.0f, GroundGap);
	
	return !GetWorld()->OverlapBlockingTestByChannel(Center, Transform.GetRotation(), ECC_Pawn, FCollisionShape::MakeBox(Extent));
}

void UBuildingComponent::InitPreviewMesh()
{
	PreviewMesh = NewObject<UStaticMeshComponent>(GetOwner());
	PreviewMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PreviewMesh->SetCastShadow(false);
	PreviewMesh->SetVisibility(false);
	PreviewMesh->RegisterComponent();
}
