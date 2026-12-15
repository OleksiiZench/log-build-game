// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/Actor.h"

#include "CoreMinimal.h"

#include "Interaction/Interactable.h"

#include "LogPile.generated.h"

class UStaticMeshComponent;




UCLASS()
class LOGBUILD_API ALogPile : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:
	ALogPile();
	
	//~ Begin IInteractable Interface
	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
	//~ End IInteractable Interface

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
};
