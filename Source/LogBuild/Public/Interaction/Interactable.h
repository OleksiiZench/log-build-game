// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "UObject/Interface.h"

#include "CoreMinimal.h"

#include "Interactable.generated.h"



// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};




class LOGBUILD_API IInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(APawn *InstigatorPawn);
};
