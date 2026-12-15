// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Carry/CarryComponent.h"

#include "Engine/Engine.h"

UCarryComponent::UCarryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	
	LogCount = 0;
}

bool UCarryComponent::AddLog()
{
	if (IsFull())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Hands are full"));
		
		return false;
	}
	
	++LogCount;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("Carrying %d/%d logs"), LogCount, MaxLogs));
	
	return true;
}

bool UCarryComponent::RemoveLog()
{
	if (!HasLog())
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("No log in hands"));
		
		return false;
	}
	
	--LogCount;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("Carrying %d/%d logs"), LogCount, MaxLogs));
	
	return true;
}

bool UCarryComponent::HasLog() const
{
	return LogCount > 0;
}

bool UCarryComponent::IsFull() const
{
	return LogCount >= MaxLogs;
}

int32 UCarryComponent::GetLogCount() const
{
	return LogCount;
}
