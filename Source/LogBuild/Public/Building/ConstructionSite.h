// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"

#include "CoreMinimal.h"

#include "ConstructionSite.generated.h"

class UStaticMeshComponent;
class UStaticMesh;
class UWallDefinition;




UCLASS()
class LOGBUILD_API AConstructionSite : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	AConstructionSite();
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	//~ Begin IInteractable Interface
	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
	//~ End IInteractable Interface
	
	void Init(UWallDefinition* InDefinition, UMaterialInterface* GhostMaterial);
	int32 GetConnectorCount() const;
	bool IsConnectorFree(int32 Index) const;
	void SetConnectorOccupied(int32 Index);
	FTransform GetConnectorWorldTransform(int32 Index) const;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> GhostMeshComponent;
	
	UPROPERTY()
	TObjectPtr<UWallDefinition> Definition;
	
	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UStaticMeshComponent>> PlacedLogs;
	
	TArray<bool> ConnectorsOccupied;
	int32 NextSlot;
};
