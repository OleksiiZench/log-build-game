// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"

#include "CoreMinimal.h"

#include "InteractionComponent.generated.h"




UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOGBUILD_API UInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionComponent();
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void TryInteract();
	
protected:
	UPROPERTY(EditAnywhere, Category = "Interaction")
	float InteractDistance;
	
	UPROPERTY(EditAnywhere, Category = "Interaction")
	bool bDrawDebug;
	
private:
	TWeakObjectPtr<AActor> FocusedActor;
	
	AActor* FindInteractable() const;
};
