// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Carry/CarryComponent.h"

#include "Engine/Engine.h"

UCarryComponent::UCarryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	
	Hands.Init(EHandItem::None, 2);
}

bool UCarryComponent::AddLog()
{
	for (EHandItem &Item : Hands)
	{
		if (Item == EHandItem::None)
		{
			Item = EHandItem::Log;
			OnHandsChanged.Broadcast();
			
			return true;
		}
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Hands are full"));
	
	return false;
}

bool UCarryComponent::RemoveLog()
{
	for (int32 i = Hands.Num() - 1; i >= 0; --i)
	{
		if (Hands[i] == EHandItem::Log)
		{
			Hands[i] = EHandItem::None;
			OnHandsChanged.Broadcast();
			
			return true;
		}
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("No log in hands"));
	
	return false;
}

bool UCarryComponent::HasLog() const
{
	return Hands.Contains(EHandItem::Log);
}

bool UCarryComponent::IsFull() const
{
	return !Hands.Contains(EHandItem::None);
}

EHandItem UCarryComponent::GetHandItem(EHand Hand) const
{
	return Hands[static_cast<int32>(Hand)];
}
