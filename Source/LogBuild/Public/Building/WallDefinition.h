// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Engine/DataAsset.h"

#include "CoreMinimal.h"

#include "WallDefinition.generated.h"

class UStaticMesh;
class UTexture2D;




USTRUCT(BlueprintType)
struct FWallSlot
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMesh> Mesh = nullptr;
	
	UPROPERTY(EditAnywhere)
	FTransform Transform;
};




UCLASS(BlueprintType)
class LOGBUILD_API UWallDefinition : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMesh> PreviewMesh;
	
	UPROPERTY(EditAnywhere)
	TArray<FWallSlot> Slots;
	
	UPROPERTY(EditAnywhere)
	TArray<FTransform> Connectors;
	
	UPROPERTY(EditAnywhere, Category="Menu")
	TObjectPtr<UTexture2D> MenuIcon;
};
