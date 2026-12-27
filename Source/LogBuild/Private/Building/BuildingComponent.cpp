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
#include "LogBuild.h"
#include "Building/ConstructionSubsystem.h"

namespace
{
	constexpr float NodeTolerance = 15.0f;
	
	constexpr float SameDirectionDot = 0.7f;
}

UBuildingComponent::UBuildingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	PlacementDistance = 400.0f;
	MaxSlopeAngle = 25.0f;
	bCanPlace = false;
	SnapRadius = 150.0f;
	bSnapped = false;
	SelectedIndex = INDEX_NONE;
	bHasPending = false;
	DemolishDistance = 350.0f;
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
	
	SelectedIndex = CurrentWall ? Index : INDEX_NONE;
	
	PreviewMesh->SetStaticMesh(CurrentWall ? CurrentWall->PreviewMesh.Get() : nullptr);
	PreviewMesh->SetVisibility(false);
	bCanPlace = false;
	bSnapped = false;
	
	CurrentConnections.Reset();
	SetComponentTickEnabled(CurrentWall != nullptr);
}

bool UBuildingComponent::BeginPlacement()
{
	if (!bCanPlace || !CurrentWall || !PreviewMesh)
		return false;
	
	PendingWall = CurrentWall;
	PendingTransform = PreviewMesh->GetComponentTransform();
	bHasPending = true;
	
	return true;
}

void UBuildingComponent::CommitPlacement()
{
	if (!bHasPending)
		return;
	
	UWallDefinition *Wall = PendingWall.Get();
	const FTransform Transform = PendingTransform;
	CancelPlacement();
	
	if (!Wall)
		return;
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	
	AConstructionSite *Site = GetWorld()->SpawnActor<AConstructionSite>(AConstructionSite::StaticClass(), Transform, SpawnParams);
	if (!Site)
		return;
	
	Site->Init(Wall, GhostMaterial);
}

void UBuildingComponent::CancelPlacement()
{
	bHasPending = false;
	PendingWall.Reset();
}

bool UBuildingComponent::HasPendingPlacement() const
{
	return bHasPending;
}

const TArray<TObjectPtr<UWallDefinition>>& UBuildingComponent::GetWalls() const
{
	return Walls;
}

int32 UBuildingComponent::GetSelectedIndex() const
{
	return SelectedIndex;
}

bool UBuildingComponent::BeginDemolish()
{
	const APawn *Pawn = Cast<APawn>(GetOwner());
	const APlayerController *PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (!PC)
		return false;
	
	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector End = ViewLocation + ViewRotation.Vector() * DemolishDistance;
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Pawn);
	
	FHitResult HitResult;
	if (!GetWorld()->LineTraceSingleByChannel(HitResult, ViewLocation, End, ECC_Visibility, QueryParams))
		return false;
	
	AConstructionSite *Site = Cast<AConstructionSite>(HitResult.GetActor());
	if (!Site)
		return false;
	
	DemolishTarget = Site;
	return true;
}

void UBuildingComponent::CommitDemolish()
{
	if (AConstructionSite *Site = DemolishTarget.Get())
		Site->Destroy();
	
	DemolishTarget.Reset();
}

void UBuildingComponent::CancelDemolish()
{
	DemolishTarget.Reset();
}

bool UBuildingComponent::HasPendingDemolish() const
{
	return DemolishTarget.IsValid();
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
		bSnapped = false;
		return;
	}
	
	const FRotator Rotation(0.0f, ViewRotation.Yaw + MeshYawOffset, 0.0f);
	
	FVector Location = HitResult.ImpactPoint;
	Location.Z -= PreviewMesh->GetStaticMesh()->GetBoundingBox().Min.Z;
	
	const FTransform FreeTransform(Rotation, Location);
	FTransform Transform = FreeTransform;
	
	bSnapped = FindSnap(HitResult.ImpactPoint, FreeTransform, CurrentSnap);
	if (bSnapped)
		Transform = CurrentSnap.Transform;
	
	PreviewMesh->SetWorldTransform(Transform);
	FindConnections(Transform, CurrentConnections);
	bCanPlace = IsPlacementValid(Transform, HitResult.ImpactNormal);
	
	UMaterialInterface* Material = bCanPlace ? ValidMaterial : InvalidMaterial;
	for (int32 i = 0; i < PreviewMesh->GetNumMaterials(); ++i)
		PreviewMesh->SetMaterial(i, Material);
}

bool UBuildingComponent::IsPlacementValid(const FTransform& Transform, const FVector& GroundNormal) const
{
	if (!bSnapped && GroundNormal.Z < FMath::Cos(FMath::DegreesToRadians(MaxSlopeAngle)))
		return false;
	
	const FBox Box = PreviewMesh->GetStaticMesh()->GetBoundingBox();
	
	constexpr float GroundGap = 10.0f;
	FVector Center = Transform.TransformPosition(Box.GetCenter());
	Center.Z += GroundGap;
	const FVector Extent = Box.GetExtent() - FVector(2.0f, 2.0f, GroundGap);
	
	FCollisionQueryParams QueryParams;
	for (const FConnection &Connection : CurrentConnections)
	{
		QueryParams.AddIgnoredActor(Connection.Site.Get());
	}
	
	const FCollisionShape Shape = FCollisionShape::MakeBox(Extent);
	const FQuat Rotation = Transform.GetRotation();
	
	if (GetWorld()->OverlapBlockingTestByChannel(Center, Rotation, ECC_Pawn, Shape, QueryParams))
		return false;
	
	return !GetWorld()->OverlapBlockingTestByChannel(Center, Rotation, ECC_Building, Shape, QueryParams);
}

void UBuildingComponent::InitPreviewMesh()
{
	PreviewMesh = NewObject<UStaticMeshComponent>(GetOwner());
	PreviewMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PreviewMesh->SetCastShadow(false);
	PreviewMesh->SetVisibility(false);
	PreviewMesh->RegisterComponent();
}

bool UBuildingComponent::FindSnap(const FVector& AimPoint, const FTransform& FreeTransform, FSnapResult& Out) const
{
	if (!CurrentWall || CurrentWall->Connectors.IsEmpty() || !PreviewMesh->GetStaticMesh())
		return false;
	
	AConstructionSite *Site = nullptr;
	int32 SiteConnector = INDEX_NONE;
	if (!FindNearestFreeConnector(AimPoint, Site, SiteConnector))
		return false;
	
	return ChooseBestAlignment(Site, SiteConnector, AimPoint, FreeTransform, Out);
}

bool UBuildingComponent::FindNearestFreeConnector(const FVector& AimPoint, AConstructionSite*& OutSite, int32& OutConnector) const
{
	OutSite = nullptr;
	OutConnector = INDEX_NONE;
	
	const UConstructionSubsystem *Subsystem = GetWorld()->GetSubsystem<UConstructionSubsystem>();
	if (!Subsystem)
		return false;
	
	const float RadiusSq = FMath::Square(SnapRadius);
	float BestDistSq = RadiusSq;
	
	for (const TWeakObjectPtr<AConstructionSite> &SitePtr : Subsystem->GetSites())
	{
		AConstructionSite *Site = SitePtr.Get();
		if (!Site)
			continue;
		
		for (int32 i = 0; i < Site->GetConnectorCount(); ++i)
		{
			const FTransform Connector = Site->GetConnectorWorldTransform(i);
			const float DistSq = FVector::DistSquaredXY(AimPoint, Connector.GetLocation());
			if (DistSq >= RadiusSq || !HasFreeDirection(Connector))
				continue;
			
			if (DistSq < BestDistSq)
			{
				BestDistSq = DistSq;
				OutSite = Site;
				OutConnector = i;
			}
		}
	}
	
	return OutSite != nullptr;
}

bool UBuildingComponent::ChooseBestAlignment(AConstructionSite* Site, int32 SiteConnector, const FVector& AimPoint, const FTransform& FreeTransform, FSnapResult& Out) const
{
	const FTransform SiteTransform = Site->GetConnectorWorldTransform(SiteConnector);
	const FBox Box = PreviewMesh->GetStaticMesh()->GetBoundingBox();
	const float FreeYaw = FreeTransform.Rotator().Yaw;
	
	float BestYawDelta = TNumericLimits<float>::Max();
	float BestCenterDistSq = TNumericLimits<float>::Max();
	bool bFound = false;
	
	for (int32 p = 0; p < CurrentWall->Connectors.Num(); ++p)
	{
		for (const float Extra : {0.0f, 90.0f, -90.0f})
		{
			const FVector BodyDirection = FRotator(0.0f, SiteTransform.Rotator().Yaw + Extra, 0.0f).Vector();
			if (IsDirectionOccupied(SiteTransform.GetLocation(), BodyDirection))
				continue;
			
			const FTransform Target(
				FRotator(0.0f, SiteTransform.Rotator().Yaw + 180.0f + Extra, 0.0f),
				SiteTransform.GetLocation());
			
			const FTransform T = CurrentWall->Connectors[p].Inverse() * Target;
			
			const float YawDelta = FMath::Abs(FMath::FindDeltaAngleDegrees(FreeYaw, T.Rotator().Yaw));
			const float CenterDistSq = FVector::DistSquaredXY(T.TransformPosition(Box.GetCenter()), AimPoint);
			
			const bool bBetterYaw = YawDelta < BestYawDelta - 1.0f;
			const bool bSameYaw = FMath::Abs(YawDelta - BestYawDelta) <= 1.0f;
			
			if (bBetterYaw || (bSameYaw && CenterDistSq < BestCenterDistSq))
			{
				BestYawDelta = YawDelta;
				BestCenterDistSq = CenterDistSq;
				bFound = true;
				
				Out.Site = Site;
				Out.SiteConnector = SiteConnector;
				Out.PrevConnector = p;
				Out.Transform = T;
			}
		}
	}
	
	return bFound;
}

void UBuildingComponent::FindConnections(const FTransform& Transform, TArray<FConnection>& Out) const
{
	Out.Reset();
	
	const UConstructionSubsystem *Subsystem = GetWorld()->GetSubsystem<UConstructionSubsystem>();
	if (!CurrentWall || !Subsystem)
		return;
	
	for (const TWeakObjectPtr<AConstructionSite> &SitePtr : Subsystem->GetSites())
	{
		AConstructionSite *Site = SitePtr.Get();
		if (!Site)
			continue;
		
		for (int32 i = 0; i < Site->GetConnectorCount(); ++i)
		{
			const FTransform SiteConnector = Site->GetConnectorWorldTransform(i);
			
			for (int32 p = 0; p < CurrentWall->Connectors.Num(); ++p)
			{
				const FTransform PreviewConnector = CurrentWall->Connectors[p] * Transform;
				if (FVector::DistSquared(SiteConnector.GetLocation(), PreviewConnector.GetLocation()) > FMath::Square(NodeTolerance))
					continue;
				
				const float Dot = FVector::DotProduct(SiteConnector.GetUnitAxis(EAxis::X), PreviewConnector.GetUnitAxis(EAxis::X));
				if (Dot > SameDirectionDot)
					continue;
				
				FConnection Connection;
				Connection.Site = Site;
				Connection.SiteConnector = i;
				Connection.PreviewConnector = p;
				Out.Add(Connection);
			}
		}
	}
}

bool UBuildingComponent::IsDirectionOccupied(const FVector &NodePos, const FVector &Direction) const
{
	const UConstructionSubsystem *Subsystem = GetWorld()->GetSubsystem<UConstructionSubsystem>();
	if (!Subsystem)
		return false;
	
	for (const TWeakObjectPtr<AConstructionSite> &SitePtr : Subsystem->GetSites())
	{
		const AConstructionSite *Site = SitePtr.Get();
		if (!Site)
			continue;
		
		for (int32 i = 0; i < Site->GetConnectorCount(); ++i)
		{
			const FTransform Connector = Site->GetConnectorWorldTransform(i);
			if (FVector::DistSquared(Connector.GetLocation(), NodePos) > FMath::Square(NodeTolerance))
				continue;
			
			const FVector BodyDirection = -Connector.GetUnitAxis(EAxis::X);
			if (FVector::DotProduct(BodyDirection, Direction) > SameDirectionDot)
				return true;
		}
	}
	
	return false;
}

bool UBuildingComponent::HasFreeDirection(const FTransform &Connector) const
{
	const FVector NodePos = Connector.GetLocation();
	const FVector Outward = Connector.GetUnitAxis(EAxis::X);
	
	for (const float Extra : {0.0f, 90.0f, -90.0f})
	{
		if (!IsDirectionOccupied(NodePos, FRotator(0.0f, Extra, 0.0f).RotateVector(Outward)))
			return true;
	}
	
	return false;
}
