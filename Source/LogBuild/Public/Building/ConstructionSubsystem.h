// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Subsystems/WorldSubsystem.h"

#include "CoreMinimal.h"

#include "ConstructionSubsystem.generated.h"

class AConstructionSite;




UCLASS()
class LOGBUILD_API UConstructionSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	void RegisterSite(AConstructionSite *Site);
	void UnregisterSite(AConstructionSite *Site);
	
	const TArray<TWeakObjectPtr<AConstructionSite>> &GetSites() const;
	
private:
	TArray<TWeakObjectPtr<AConstructionSite>> Sites;
};
