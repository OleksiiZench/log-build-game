// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"

#include "CoreMinimal.h"

#include "BuildingComponent.generated.h"

class UWallDefinition;
class AConstructionSite;




UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOGBUILD_API UBuildingComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UBuildingComponent();
	
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SelectWall(int32 Index);
	bool BeginPlacement();
	void CommitPlacement();
	void CancelPlacement();
	bool HasPendingPlacement() const;
	const TArray<TObjectPtr<UWallDefinition>>& GetWalls() const;
	int32 GetSelectedIndex() const;
	bool BeginDemolish();
	void CommitDemolish();
	void CancelDemolish();
	bool HasPendingDemolish() const;
	
protected:
	UPROPERTY(EditAnywhere, Category="Building")
	TArray<TObjectPtr<UWallDefinition>> Walls;
	
	UPROPERTY(EditAnywhere, Category="Building")
	TObjectPtr<UMaterialInterface> GhostMaterial;
	
	UPROPERTY(EditAnywhere, Category="Building")
	TObjectPtr<UMaterialInterface> ValidMaterial;
	
	UPROPERTY(EditAnywhere, Category="Building")
	TObjectPtr<UMaterialInterface> InvalidMaterial;
	
	UPROPERTY(EditAnywhere, Category="Building")
	float PlacementDistance;
	
	UPROPERTY(EditAnywhere, Category="Building")
	float MaxSlopeAngle;
	
	UPROPERTY(EditAnywhere, Category="Building")
	float MeshYawOffset;
	
	UPROPERTY(EditAnywhere, Category="Building|Snap")
	float SnapRadius;
	
	UPROPERTY(EditAnywhere, Category="Building")
	float DemolishDistance;
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> PreviewMesh;
	
	UPROPERTY(Transient)
	TObjectPtr<UWallDefinition> CurrentWall;
	
	struct FSnapResult
	{
		TWeakObjectPtr<AConstructionSite> Site;
		int32 SiteConnector = INDEX_NONE;
		int32 PrevConnector = INDEX_NONE;
		FTransform Transform;
	};
	
	struct FConnection
	{
		TWeakObjectPtr<AConstructionSite> Site;
		int32 SiteConnector = INDEX_NONE;
		int32 PreviewConnector = INDEX_NONE;
	};
	
	bool bCanPlace;
	FSnapResult CurrentSnap;
	bool bSnapped;
	TArray<FConnection> CurrentConnections;
	bool bHasPending;
	TWeakObjectPtr<UWallDefinition> PendingWall;
	FTransform PendingTransform;
	int32 SelectedIndex;
	TWeakObjectPtr<AConstructionSite> DemolishTarget;
	
	void UpdatePreview();
	bool IsPlacementValid(const FTransform &Transform, const FVector &GroundNormal) const;
	void InitPreviewMesh();
	bool FindSnap(const FVector &AimPoint, const FTransform &FreeTransform, FSnapResult &Out) const;
	bool FindNearestFreeConnector(const FVector& AimPoint, AConstructionSite*& OutSite, int32& OutConnector) const;
	bool ChooseBestAlignment(AConstructionSite* Site, int32 SiteConnector, const FVector& AimPoint, const FTransform& FreeTransform, FSnapResult& Out) const;
	void FindConnections(const FTransform &Transform, TArray<FConnection>& Out) const;
	bool IsDirectionOccupied(const FVector &NodePos, const FVector &Direction) const;
	bool HasFreeDirection(const FTransform &Connector) const;
};
