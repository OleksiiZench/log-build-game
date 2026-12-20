// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/Actor.h"
#include "Interaction/Interactable.h"

#include "CoreMinimal.h"

#include "DroppedLog.generated.h"

class UStaticMeshComponent;




UCLASS()
class LOGBUILD_API ADroppedLog : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ADroppedLog();
	
	virtual void BeginPlay() override;
	
	//~ Begin IInteractable Interface
	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
	//~ End IInteractable Interface
	
	void Throw(const FVector &Velocity);
	
protected:
	UPROPERTY(EditAnywhere, Category="Physics")
	float MassKg;
	
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
};