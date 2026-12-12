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

	//~ Begin IInteractable Interface
	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
	//~ End IInteractable Interface
	
	void Init(UWallDefinition* InDefinition, UMaterialInterface* GhostMaterial);

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> GhostMeshComponent;
	
	UPROPERTY()
	TObjectPtr<UWallDefinition> Definition;
	
	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UStaticMeshComponent>> PlacedLogs;
	
	int32 NextSlot;
};
