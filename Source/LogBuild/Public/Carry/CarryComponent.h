// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"

#include "CoreMinimal.h"

#include "CarryComponent.generated.h"

class ADroppedLog;

DECLARE_MULTICAST_DELEGATE(FOnHandsChanged);




UENUM(BlueprintType)
enum class EHand : uint8
{
	Left,
	Right
};

UENUM(BlueprintType)
enum class EHandItem : uint8
{
	None,
	Log,
	Hammer
};




UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LOGBUILD_API UCarryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCarryComponent();
	
	bool AddLog();
	bool RemoveLog();
	bool HasLog() const;
	bool IsFull() const;
	EHandItem GetHandItem(EHand Hand) const;
	bool DropLog();
	bool ToggleHammer();
	bool IsHammerEquipped() const;
	
	FOnHandsChanged OnHandsChanged;
	
protected:
	UPROPERTY(EditAnywhere, Category="Carry|Drop")
	TSubclassOf<ADroppedLog> DroppedLogClass;

	UPROPERTY(EditAnywhere, Category="Carry|Drop")
	float DropDistance;

	UPROPERTY(EditAnywhere, Category="Carry|Drop")
	float ThrowSpeed;
	
private:
	TArray<EHandItem> Hands;
};
