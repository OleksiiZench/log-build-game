// Copyright (c) 2026 ProjectGZ. All Rights Reserved.


#include "Carry/CarryComponent.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

#include "Carry/DroppedLog.h"

UCarryComponent::UCarryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	
	DropDistance = 100.0f;
	ThrowSpeed = 350.0f;
	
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

bool UCarryComponent::DropLog()
{
	const APawn *Pawn = Cast<APawn>(GetOwner());
	const APlayerController *PC = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (!PC || !DroppedLogClass || !HasLog())
		return false;
	
	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector Forward = ViewRotation.Vector();
	
	FVector SpawnLocation = ViewLocation + Forward * DropDistance;
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Pawn);
	
	FHitResult HitResult;
	if (GetWorld()->LineTraceSingleByChannel(HitResult, ViewLocation, SpawnLocation, ECC_Visibility, QueryParams))
		SpawnLocation = HitResult.ImpactPoint - Forward * 30.0f;
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	ADroppedLog *Log = GetWorld()->SpawnActor<ADroppedLog>(DroppedLogClass, SpawnLocation, FRotator(0.0f, ViewRotation.Yaw, 0.0f), SpawnParams);
	if (!Log)
		return false;
	
	RemoveLog();
	Log->Throw(Forward * ThrowSpeed);
	
	return true;
}

bool UCarryComponent::ToggleHammer()
{
	EHandItem &Right = Hands[static_cast<int32>(EHand::Right)];
	
	if (Right == EHandItem::Hammer)
		Right = EHandItem::None;
	else if (Right == EHandItem::None)
		Right = EHandItem::Hammer;
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Right hand is busy"));
		
		return false;
	}
	
	OnHandsChanged.Broadcast();
	
	return true;
}

bool UCarryComponent::IsHammerEquipped() const
{
	return Hands[static_cast<int32>(EHand::Right)] == EHandItem::Hammer;
}
