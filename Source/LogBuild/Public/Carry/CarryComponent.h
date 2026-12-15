// Copyright (c) 2026 ProjectGZ. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"

#include "CoreMinimal.h"

#include "CarryComponent.generated.h"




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
	int32 GetLogCount() const;
	
	static constexpr int32 MaxLogs = 2;
	
private:
	int32 LogCount;
};
