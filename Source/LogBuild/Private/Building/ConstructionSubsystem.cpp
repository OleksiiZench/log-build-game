// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Building/ConstructionSubsystem.h"

#include "Building/ConstructionSite.h"

void UConstructionSubsystem::RegisterSite(AConstructionSite *Site)
{
	Sites.AddUnique(Site);
}

void UConstructionSubsystem::UnregisterSite(AConstructionSite *Site)
{
	Sites.Remove(Site);
}

const TArray<TWeakObjectPtr<AConstructionSite>> &UConstructionSubsystem::GetSites() const
{
	return Sites;
}
