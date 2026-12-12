// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "GameFramework/Actor.h"

#include "CoreMinimal.h"

#include "ConstructionSite.generated.h"

class UStaticMeshComponent;
class UStaticMesh;




UCLASS()
class LOGBUILD_API AConstructionSite : public AActor
{
	GENERATED_BODY()
	
public:	
	AConstructionSite();

	void Init(UStaticMesh* InMesh);

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
};
