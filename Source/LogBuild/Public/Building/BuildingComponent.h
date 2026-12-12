// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"

#include "CoreMinimal.h"

#include "BuildingComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOGBUILD_API UBuildingComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UBuildingComponent();
	
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void SelectWall(int32 Index);
	void PlaceWall();
	
protected:
	UPROPERTY(EditAnywhere, Category="Building")
	TArray<TObjectPtr<UStaticMesh>> WallMeshes;
	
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
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> PreviewMesh;
	
	bool bCanPlace;
	
	void UpdatePreview();
	bool IsPlacementValid(const FTransform &Transform, const FVector &GroundNormal) const;
	
	void InitPreviewMesh();
};
